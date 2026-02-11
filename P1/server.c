/**************************************************************************
*	This is a simple echo server.  This demonstrates the steps to set up
*	a streaming server.
**************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <resolv.h>
#include <arpa/inet.h>
#include <errno.h>
#include <unistd.h>


#define SERVER_PORT		9999
#define MAXBUF		1024

char buffer[MAXBUF];

int procesar_peticion(int fd){
	bool open_file = false;
	int n_bytes = recv(fd, buffer, MAXBUF, 0);
	if(n_bytes < 0){
		printf("Error recv");
		exit(-1);
	}
	printf("%s", buffer);

	char *respuesta404 = "HTTP/1.0 404 FILE NOT FOUND\r\n\r\n FILE NOT FOUND";
	send(fd, respuesta404, strlen(respuesta404), 0);

	char *respuesta200 = "HTTP/1.0 404 OK\r\n\r\n OK";
	send(fd, respuesta200, strlen(respuesta200), 0);


	return 1;

}


int main(void)
{   int sockfd;
	struct sockaddr_in self;
	

	// Creamos el socket tipo TCP */
    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
	{
		perror("Error en la creación del socket");
		exit(errno);
	}

	// Inicializamos estructura de dirección y puerto
	bzero(&self, sizeof(self));
	self.sin_family = AF_INET;
	self.sin_port = htons(SERVER_PORT);
	self.sin_addr.s_addr = INADDR_ANY;

	// Ligamos puerto al socket
    if ( bind(sockfd, (struct sockaddr*)&self, sizeof(self)) != 0 )
	{
		perror("socket--bind");
		exit(errno);
	}

	// OK, listos para escuchar...
	if ( listen(sockfd, 20) != 0 )
	{
		perror("socket--listen");
		exit(errno);
	}
	
	printf("Escuchando en [%s:%d]...\n", inet_ntoa(self.sin_addr), ntohs(self.sin_port));

	while (1)
	{	int clientfd;
		struct sockaddr_in client_addr;
		int addrlen=sizeof(client_addr);

		// Aceptamos conexiones
		clientfd = accept(sockfd, (struct sockaddr*)&client_addr, &addrlen);
		printf("Conexión desde [%s:%d]\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

		pid_t pid = fork();

		//De momento, solo hacemos eco
		//Vamos a procesar peticiones http send(clientfd, buffer, recv(clientfd, buffer, MAXBUF, 0), 0);
		//tengo que desenchufarme cuanto antes, entonces creamos un hijo que procesa la peticion y un padre que solo va a hacer esto
        if(pid < 0){
			printf("Error fork");
			exit(-1);
		}
		else if( pid == 0){//hijo
		//este es el hijo
		//procesar la peticion
		procesar_peticion(clientfd);
		exit(0);

		}
		
		else{//padre
		//el padre es servidor principal y solo cierra socket y se va
        // Cerramos la conexión
		close(clientfd);//todo lo que hace el padre

		}
		
	}

	close(sockfd);
	return 0;
}
