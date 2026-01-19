#include "connect.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>

int execute (int s, char *cmd) {
  FILE *f = popen(cmd, "r");
  if (!f) return -1;
  while (!feof (f)) {
    //parse through f line by line and send any output back to master
  }
  fclose(f);
  return 0;
}

int parse (int s, char *msg) {
  char *target = msg;

  //check whether the msg was targetted for this client. If no, then silently drop the packet by returning 0

  char *cmd = strchr(msg, ':');
  if (cmd == NULL) {
    printf("Incorrect formatting. Reference: TARGET: command");
    return -1;
  }

  //adjust the cmd pointer to the start of the actual command
  //adjust the terminated character to the end of the command
  //print a local statement detailing what command was recieved

  execute (s, cmd);
  return 0;
}


int init_channel (char *ip, int port, char *name) {
    char msg[CMD_LENGTH];
    struct sockaddr_in server;

    printf("[DEBUG] init_channel called with ip=%s, port=%d, name=%s\n", ip, port, name);

    // Convert the ip to network byte order
    server.sin_addr.s_addr = inet_addr(ip);
    if (server.sin_addr.s_addr == INADDR_NONE) {
        fprintf(stderr, "[ERROR] Invalid IP address: %s\n", ip);
        return -1;
    }
    // Set the server's communications domain
    server.sin_family = AF_INET;
    // Convert port to network byte order
    server.sin_port = htons(port);

    int channel = socket(AF_INET, SOCK_STREAM, 0);
    if(channel < 0) {
        perror("[ERROR] socket");
        return -1;
    }

    printf("[DEBUG] Attempting to connect to %s:%d...\n", ip, port);
    int connection_status = connect(channel, (struct sockaddr *)&server, sizeof(server));
    if (connection_status < 0) {
        perror("[ERROR] connect");
        fprintf(stderr, "[DEBUG] Failed to connect to %s:%d (channel=%d)\n", ip, port, channel);
        close(channel);
        return -1;
    }

    printf("[DEBUG] Connected successfully to %s:%d (channel=%d)\n", ip, port, channel);
    // Send a greeting message back to master by loading a string into msg (hint: snprintf will come in handy)
    respond(channel, msg);
    return channel;
}