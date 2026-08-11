#include <stddef.h>

typedef struct {
  char *code;
  int number_of_definitions;
}Dict150Response;

typedef struct{
  char *code;
  char *word;
  char *database;
  char *text;
}Dict151Response;

Dict150Response *newDict150Response();
void delDict150Response(Dict150Response *d150);

Dict151Response *newDict151Response();
void delDict151Response(Dict151Response *d150);

//Only Parameterized status responses exist here
Dict151Response *dict_responses_parse(char *raw_dict_responses);
