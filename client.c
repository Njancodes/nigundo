#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_COMMAND_CHAR_LEN 1024

#include "tharkam.h"
#include "samsarika.h"
#include "dict_response_parser.h"

void define(char *database, char *word){
  char sbuf[MAX_COMMAND_CHAR_LEN];

  snprintf(sbuf, MAX_COMMAND_CHAR_LEN, "DEFINE %s %s\n", database, word);

  send_data(sbuf, MAX_COMMAND_CHAR_LEN);
  Response response = recv_data_until_cant(500, 500);

  //Go through the whole response and get the struct
  
  char *dict_response = (char *)response.buf;
  dict_response[response.final_size] = '\0';

  Dict151Response *d = dict_responses_parse(dict_response);

  printf("%s\n", d->code);
  printf("%s\n", d->word);
  printf("%s\n", d->database);
}

int main(int argc, char **argv){
  int sockfd, numbytes;
  char rbuf[1024];
  char rrbuf[2024];

  args_t arg_result = {
    false,
    false,
    "exact",
    NULL,
    "!"
  };
  
  arg_parse(argc, argv, &arg_result);
  
  init_socket_connect("dict.dyslexicfish.net", "2628");
  recv_data(rbuf, 127);
  define(arg_result.database, arg_result.word);

  close_socket_connection();
  return 0;
}
