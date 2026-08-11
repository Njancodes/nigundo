#include <netdb.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

typedef struct{
  void *buf;
  int final_size;
}Response;

void *get_in_addr(struct sockaddr *sa);
int init_socket_connect(char *host, char *port);
ssize_t recv_data(void *dest_buf, size_t dest_size);
void send_data(void *src_buf, size_t src_size);
void close_socket_connection();
Response recv_data_until_cant(size_t initial_size, size_t increment_size);
