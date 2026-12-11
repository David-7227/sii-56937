
DAVID FERNANDEZ

# Práctica 5:

En esta práctica hemos sustituido las tuberías FIFO que comunicaban el programa cliente con el servidor por una comunicación mediante sockets, utilizando la clase Socket proporcionada por la profesora. Para ello, hemos modificado ambos programas para que el servidor espere la conexión del cliente a través de una dirección IP y un puerto, y el cliente se conecte y envíe su nombre.

Una vez establecida la conexión, el servidor envía las coordenadas de la pelota y las raquetas al cliente, mientras que este envía las teclas pulsadas para controlar el juego. Hemos mantenido el hilo encargado de recibir los comandos, la comunicación del servidor con el logger mediante FIFO y la memoria compartida entre el cliente y el bot. De esta forma, ambos programas muestran la misma partida y pueden comunicarse incluso desde ordenadores diferentes.


# Práctica 4:

Se ha separado el programa tenis en otros dos programas llamados cliente y servidor. 
Hemos utilizados tuberías e hilos para la comunicación entre dichos programas.

El cliente es el programa desde donde se controlan las teclas del juego, mientras que el servidor es el que recibe
la tecla pulsada y dibuja los movimientos. El juego se retransmite al cliente, de modo que en ambas ventanas se visualiza lo mismo.

# Práctica 3:

En esta práctica hemos utilizado la proyección de ficheros en memoria para crear un ejecutable llamado bot, el cual
se encarga de controlar la raqueta1 de forma automática.



# Práctica 2:

Se ha implementado un programa logger que recibe
información del juego de tenis mediante una tubería
FIFO.
Funciones nuevas:

	* Recepción y visualización de los mensajes en el logger.
	* Finalización automática del juego cuando un jugador
  	alcanza 3 puntos.
	* Finalización del logger al cerrarse la comunicación.





# Sistemas Informáticos Industriales

![UPM](https://img.shields.io/badge/UPM-ETSIDI-red)
![Curso](https://img.shields.io/badge/Curso-2026--2027-blue)
![Lenguaje](https://img.shields.io/badge/C-Programming-00599C?logo=c)
![Linux](https://img.shields.io/badge/Linux-Ubuntu-E95420?logo=ubuntu)
![Git](https://img.shields.io/badge/Git-Version%20Control-F05032?logo=git)

Material docente de la asignatura **Sistemas Informáticos Industriales** de la **Escuela Técnica Superior de Ingeniería y Diseño Industrial (ETSIDI)** de la **Universidad Politécnica de Madrid (UPM)**.

---

## 📖 Descripción

Este repositorio contiene el material utilizado en las prácticas de la asignatura **Sistemas Informáticos Industriales**, incluyendo los guiones y el código de inicio.

El objetivo de la asignatura es introducir en el desarrollo de aplicaciones para sistemas informáticos industriales, haciendo especial énfasis en el uso del lenguaje C y del sistema operativo Linux.

---

## 📚 Wiki

La documentación detallada de cada una de las prácticas se encuentra en la Wiki del repositorio.

➡️ **Acceso a la Wiki:**  
https://github.com/raquelcedazo/sistemas-informaticos-industriales/wiki

---

## 🎓 Profesorado

Asignatura impartida por el **Departamento de Ingeniería Eléctrica, Electrónica, Automática y Física Aplicada** de la **Universidad Politécnica de Madrid**:

- **Raquel Cedazo** *(coordinadora de las prácticas)*
- **David Álvarez**
- **Imanol Izcara**

---

## 🤝 Contribuciones

Este repositorio tiene finalidad exclusivamente docente.

Si detectas algún error o tienes alguna sugerencia de mejora, puedes comunicarlo al profesorado de la asignatura.
