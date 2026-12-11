// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoCliente.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundo::CMundo()
{
	Init();
}

CMundo::~CMundo()
{
    
    socketServidor.Close();
  
    if (datosMem != nullptr)
    {
        munmap(datosMem, sizeof(DatosMemCompartida));
    }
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
	//
static int contador = 0;

contador++;

if (contador % 10==0)
{
    printf("CLIENTE: OnTimer numero %d\n", contador);
    fflush(stdout);
}
	//

     char cad[200] = {};

    // Recibir las coordenadas del servidor mediante socket
    
    int recibidos = 0;
    
    //
static bool primeraVez = true;

if (primeraVez)
{
    printf("CLIENTE: Esperando coordenadas\n");
    fflush(stdout);
}

   //
   
   
    while (recibidos < sizeof(cad))
    {
        int leidos = socketServidor.Receive(
            cad + recibidos,
            sizeof(cad) - recibidos
        );

        if (leidos <= 0)
        {
            printf("Se ha cerrado la conexion con el servidor\n");
            exit(0);
        }
        
        //
        if (primeraVez)
{
    printf("CLIENTE: He recibido %d bytes\n", leidos);
    fflush(stdout);
}
	//
	
        recibidos += leidos;
    }
    
    	//
    if (primeraVez)
{
    printf("CLIENTE: He recibido los 200 bytes correctamente\n");
    fflush(stdout);
    primeraVez = false;
}
	//
  
    // Convertir la cadena recibida en valores numéricos
    int valores = sscanf(cad,
                        "%f %f %f %f %f %f %f %f %f %f %d %d",
                        &esfera.centro.x,
                        &esfera.centro.y,
                        &jugador1.x1,
                        &jugador1.y1,
                        &jugador1.x2,
                        &jugador1.y2,
                        &jugador2.x1,
                        &jugador2.y1,
                        &jugador2.x2,
                        &jugador2.y2,
                        &puntos1,
                        &puntos2);

    if (valores != 12)
    {
        printf("Error al interpretar las coordenadas\n");
        return;
    }

    // Actualizar los datos compartidos con el bot
    datosMem->esfera = esfera;
    datosMem->raqueta1 = jugador1;
    
    // Enviar al servidor las órdenes del bot

	int accionActual = datosMem->accion;

	if (accionActual != accionAnteriorBot){
    		char tecla;

    		if(accionActual==1){
    		
    			tecla='w';
    		
    		}
    		else if(accionActual==-1){
    		
    			tecla='s';
    		
    		}
    		else{
    			tecla='1';
    		}
    		
    		if (socketServidor.Send(&tecla, 1) == 1){
    			accionAnteriorBot = accionActual;
		}
		else{
    			printf("Error al enviar la orden del bot\n");
		}
    		
	}
}
void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
    if (key == 'w' || key == 's' || key == 'o' || key == 'l')
    {
        char cad[2];

        sprintf(cad, "%c", key);

        if (socketServidor.Send(cad, 1) != 1)
        {
            printf("Error al enviar la tecla\n");
        }
    }
}

void CMundo::OnKeyboardUp(unsigned char key, int x, int y)
{
    char orden;

    if (key == 'w' || key == 's')
    {
        orden = '1';
    }
    else if (key == 'o' || key == 'l')
    {
        orden = '2';
    }
    else
    {
        return;
    }

    if (socketServidor.Send(&orden, 1) != 1)
    {
        printf("Error al enviar la liberacion de tecla\n");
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
	
	
	/* Abrir el los datos de la memoria (P3)*/
	
	fdMem=open("/tmp/DATOS_MEM_COMPARTIDA", O_CREAT|O_RDWR, 0666);
	
	if (fdMem < 0) {
    	perror("No puede abrirse el FIFO");
    	exit(1);
	}
	
	ftruncate(fdMem, sizeof(DatosMemCompartida));
	
	void* direccion;

	direccion = mmap(NULL, sizeof(DatosMemCompartida), PROT_READ | PROT_WRITE, MAP_SHARED, fdMem, 0);
	if (direccion == MAP_FAILED)
	{
		perror("Error en la proyeccion mmap"); 
		exit(1);
	}
	close(fdMem);

	datosMem = (DatosMemCompartida*)direccion;
	datosMem->accion = 0;
	datosMem->esfera = esfera;
	datosMem->raqueta1 = jugador1;
	
	/* Crear y abrir la FIFO para enviar las teclas al servidor y abrir FIFO de coordenadas (P4) 

	unlink("/tmp/FIFO_TECLAS");

	if (mkfifo("/tmp/FIFO_TECLAS", 0666) == -1)
	{
  		perror("Error al crear FIFO_TECLAS");
    		exit(1);
	}
	
	fdCoordenadas = open("/tmp/FIFO_COORDENADAS", O_RDONLY);

	if (fdCoordenadas == -1){
    		perror("Error al abrir FIFO_COORDENADAS");
    		exit(1);
	}
	
	fdTeclas = open("/tmp/FIFO_TECLAS", O_WRONLY);

	if (fdTeclas == -1)
	{
    		perror("Error al abrir FIFO_TECLAS");
    		exit(1);
	}
	*/
	
	/* Conexión con el servidor mediante socket (P5) */

	// Pedir el nombre del cliente
	char nombre[100] = {};

	printf("Introduce tu nombre: ");
	fflush(stdout);

	if (fgets(nombre, sizeof(nombre), stdin) == NULL){
    		printf("Error al leer el nombre\n");
    		exit(1);
	}

	// Eliminar el salto de línea introducido al pulsar Enter
	nombre[strcspn(nombre, "\n")] = '\0';

	// Dirección IP y puerto del servidor
	char ip[] = "127.0.0.1";
	int puerto = 5000;

	// Conectarse al servidor
	if (socketServidor.Connect(ip, puerto) == -1){
    		printf("Error al conectar con el servidor\n");
    		exit(1);
	}

	printf("Conectado al servidor\n");

	// Enviar el nombre al servidor
	if (socketServidor.Send(nombre, sizeof(nombre)) != sizeof(nombre)){
    		printf("Error al enviar el nombre\n");
    		exit(1);
	}
	
}
