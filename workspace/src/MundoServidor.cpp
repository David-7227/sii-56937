// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <pthread.h>
#include <errno.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

void* hilo_comandos(void* d)
{
      CMundo* p=(CMundo*) d;
      p->RecibeComandosJugador();
      return NULL;
}

void CMundo::RecibeComandosJugador()
{
    while (1)
    {
        unsigned char key;

        // Recibir una tecla del cliente mediante socket
        int leidos = socketCliente.Receive((char*)&key, 1);

        if (leidos <= 0)
        {
            printf("El cliente se ha desconectado\n");
            break;
        }

        // Aplicar las órdenes de movimiento
        if (key == 's') ordenJugador1 = -4;
        if (key == 'w') ordenJugador1 = 4;
        if (key == 'l') ordenJugador2 = -4;
        if (key == 'o') ordenJugador2 = 4;

        // Detener las raquetas al soltar las teclas
        if (key == '1') ordenJugador1 = 0;
        if (key == '2') ordenJugador2 = 0;
    }
}


CMundo::CMundo()
{
	Init();
}

CMundo::~CMundo()
{
    
    if (fd >= 0)
    {
        close(fd);
    }

    
    if (hiloCreado)
    {
        pthread_cancel(idh1);
        pthread_join(idh1, NULL);
    }

    
    socketCliente.Close();
    socketConexion.Close();
}

void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundo::OnTimer(int value)
{
    // Aplicar las órdenes recibidas del cliente

    jugador1.velocidad.y = ordenJugador1.load();
    jugador2.velocidad.y = ordenJugador2.load();

    // Mover las raquetas y la pelota

    jugador1.Mueve(0.025f);
    jugador2.Mueve(0.025f);
    esfera.Mueve(0.025f);

    // Comprobar colisiones con las paredes

    int i;

    for (i = 0; i < paredes.size(); i++)
    {
        paredes[i].Rebota(esfera);
        paredes[i].Rebota(jugador1);
        paredes[i].Rebota(jugador2);
    }

    // Comprobar colisiones con las raquetas

    jugador1.Rebota(esfera);
    jugador2.Rebota(esfera);

    // Comprobar si marca el jugador 2

    if (fondo_izq.Rebota(esfera))
    {
        esfera.centro.x = 0;
        esfera.centro.y = rand() / (float)RAND_MAX;
        esfera.velocidad.x = 2 + 2 * rand() / (float)RAND_MAX;
        esfera.velocidad.y = 2 + 2 * rand() / (float)RAND_MAX;

        puntos2++;

        char mensaje[100];

        sprintf(mensaje,
                "Jugador 2 marca 1 punto, lleva un total de %d puntos.\n",
                puntos2);

        write(fd, mensaje, strlen(mensaje));
    }

    // Comprobar si marca el jugador 1

    if (fondo_dcho.Rebota(esfera))
    {
        esfera.centro.x = 0;
        esfera.centro.y = rand() / (float)RAND_MAX;
        esfera.velocidad.x = -2 - 2 * rand() / (float)RAND_MAX;
        esfera.velocidad.y = -2 - 2 * rand() / (float)RAND_MAX;

        puntos1++;

        char mensaje[100];

        sprintf(mensaje,
                "Jugador 1 marca 1 punto, lleva un total de %d puntos.\n",
                puntos1);

        write(fd, mensaje, strlen(mensaje));
    }

    // Enviar coordenadas al cliente mediante socket (P5)

    char cad[200] = {};

    snprintf(cad, sizeof(cad),
             "%f %f %f %f %f %f %f %f %f %f %d %d",
             esfera.centro.x,
             esfera.centro.y,
             jugador1.x1,
             jugador1.y1,
             jugador1.x2,
             jugador1.y2,
             jugador2.x1,
             jugador2.y1,
             jugador2.x2,
             jugador2.y2,
             puntos1,
             puntos2);

    if (socketCliente.Send(cad, sizeof(cad)) != sizeof(cad))
    {
        printf("Error al enviar coordenadas\n");
        exit(1);
    }

    // Comprobar si algún jugador gana la partida

    if (puntos1 >= 5)
    {
        char mensaje1[100];

        sprintf(mensaje1,
                "Jugador 1 gana el partido con un resultado de %d - %d.\n",
                puntos1, puntos2);

        write(fd, mensaje1, strlen(mensaje1));

        exit(0);
    }

    else if (puntos2 >= 5)
    {
        char mensaje2[100];

        sprintf(mensaje2,
                "Jugador 2 gana el partido con un resultado de %d - %d.\n",
                puntos1, puntos2);

        write(fd, mensaje2, strlen(mensaje2));

        exit(0);
    }
}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
    switch(key)
    {
        case 's': ordenJugador1 = -4; break;
        case 'w': ordenJugador1 = 4; break;
        case 'l': ordenJugador2 = -4; break;
        case 'o': ordenJugador2 = 4; break;
    }
}

void CMundo::OnKeyboardUp(unsigned char key, int x, int y)
{
    switch(key)
    {
        case 's':
        case 'w':
            ordenJugador1 = 0;
            break;

        case 'l':
        case 'o':
            ordenJugador2 = 0;
            break;
    }
}

void CMundo::Init()
{
	Plano p;
//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;
	
	/* Abrir el FIFO (P2)*/
	
	fd = open("/tmp/FIFO_LOGGER", O_WRONLY);

	if (fd < 0) {
    	perror("No puede abrirse el FIFO");
    	exit(1);
	}
	
	/* Inicializar el socket del servidor (P5) */

	char ip[] = "127.0.0.1";
	int puerto = 5000;

	if (socketConexion.InitServer(ip, puerto) == -1){
    		printf("Error al inicializar el servidor\n");
    		exit(1);
	}
	
	/* Esperar la conexión del cliente */

	printf("Esperando conexion del cliente...\n");

	socketCliente = socketConexion.Accept();

	printf("Cliente conectado\n");
	
	/* Recibir el nombre del cliente */

	char nombre[100] = {};
	int recibidos = 0;

	while (recibidos < sizeof(nombre)){
    		int n = socketCliente.Receive(nombre + recibidos,sizeof(nombre) - recibidos);

    		if (n == -1){
        		printf("Error al recibir el nombre del cliente\n");
        		exit(1);
    		}

    		recibidos += n;
	}

	nombre[99] = '\0';

	printf("Se ha conectado el cliente: %s\n", nombre);
	
	/* Crear y abrir la FIFO de coordenadas (P4) 
	
	unlink("/tmp/FIFO_COORDENADAS");

	if (mkfifo("/tmp/FIFO_COORDENADAS", 0666) == -1){
	
    		perror("Error al crear FIFO_COORDENADAS");
    		exit(1);
	}

	fdCoordenadas = open("/tmp/FIFO_COORDENADAS", O_WRONLY);

	if (fdCoordenadas == -1){
	
    		perror("Error al abrir FIFO_COORDENADAS");
    		exit(1);
	}
	*/
	
	// Crear el hilo encargado de recibir las teclas del cliente

	int error = pthread_create(&idh1, NULL, hilo_comandos, this);

	if (error != 0){
    		fprintf(stderr, "Error al crear el hilo: %s\n", strerror(error));
    		exit(1);
	}

	hiloCreado = true;
	
}
