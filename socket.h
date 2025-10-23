#include <stdio.h>

#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int start_client();
int start_server();

int recv_text(int socket, struct sockaddr_in *sockaddr, char *buffer) {
	socklen_t addr_size = sizeof(struct sockaddr_in);
	ssize_t len = recvfrom(socket, buffer, BUF_SIZE - 1, 0, (struct sockaddr *)sockaddr, &addr_size);
	if (len < 0) {
		perror("[recv_text] cant recv text.\n");
		return -1;
	}
	buffer[len] = '\0';
	return len;
}

int send_text(int socket, struct sockaddr_in sockaddr, const char *text) {
	size_t text_len = strlen(text);
	ssize_t val = sendto(socket, text, text_len, 0, (struct sockaddr *)&sockaddr, sizeof(sockaddr));
	if (val < 0) {
		perror("[send_text] cant send text.\n");
		return -1;
	}
	return 1;
}

