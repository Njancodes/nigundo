#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <poll.h>
#include "samsarika.h"

void *get_in_addr(struct sockaddr *sa)
{
    if (sa->sa_family == AF_INET) {
        return &(((struct sockaddr_in*)sa)->sin_addr);
    }

    return &(((struct sockaddr_in6*)sa)->sin6_addr);
}

int socket_fd;

Response recv_data_until_cant(size_t initial_size, size_t increment_size)
{
  size_t max_size = initial_size;
  void *response_buf;
  int jump = 0;

  response_buf = malloc(max_size);
  struct pollfd rpoll[1] = {
    {.fd=socket_fd, .events=POLLIN, .revents=0}
  };

  poll(rpoll, 1, 5000);
  while(rpoll->revents == POLLIN){
    ssize_t number_of_bytes = recv_data(response_buf + jump, max_size - jump); 
    jump += number_of_bytes;
    max_size += increment_size;
    response_buf = realloc(response_buf, max_size);
    poll(rpoll, 1, 5000);
  }

  Response response = {
    response_buf,
    max_size 
  };

  return response;
}
ssize_t recv_data(void *dest_buf, size_t dest_size)
{
  //struct pollfd rpoll[1] = {
  //  {.fd=socket_fd, .events=POLLIN, .revents=0}
  //};

  //poll(rpoll, 1, 5400);

  //printf("\nPoll RECV Info %x\n", rpoll[0].revents);
  //printf("\nShould RECV be %x\n", POLLIN);

  ssize_t number_of_bytes;
  number_of_bytes = recv(socket_fd, dest_buf, dest_size, 0);
   
  return number_of_bytes;
}
void send_data(void *src_buf, size_t src_size)
{

  //struct pollfd spoll[1] = {
  //  {.fd=socket_fd, .events=POLLOUT, .revents=0}
  //};

  //poll(spoll, 1, 5000);

  //printf("\nPoll SEND Info %x\n", spoll[0].revents);
  //printf("\nShould SEND be %x\n", POLLOUT);

  ssize_t number_of_bytes;
  number_of_bytes = send(socket_fd, src_buf, src_size, 0);
  printf("Send one nob: %d\n", number_of_bytes);
  printf("Send one data: %s", src_buf);
}
void close_socket_connection()
{
  close(socket_fd);
}

int init_socket_connect(char *host, char *port)
{
  int sockfd, numbytes;
  struct addrinfo hints, *servinfo, *p;
  int rv;
  char s[INET6_ADDRSTRLEN];
  
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;
  
  if((rv = getaddrinfo(host, port, &hints, &servinfo)) != 0 ){
    fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));
    return 1;
  }

  for(p = servinfo; p != NULL; p = p->ai_next){
    if((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1){
      perror("client: socket");
      continue;
    }

    if(connect(sockfd, p->ai_addr, p->ai_addrlen) == -1){
      perror("client: connect");
      close(sockfd);
      continue;
    }

    break;
  }
 
  if(p == NULL){
    fprintf(stderr, "client: failed to connect");
    return 2;
  }

  freeaddrinfo(servinfo);

  socket_fd = sockfd; 
}
