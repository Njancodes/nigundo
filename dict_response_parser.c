#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dict_response_parser.h"
#include "thuna.h" 

Dict150Response *newDict150Response(){
  Dict150Response *d150 = malloc(sizeof(d150));

  if(d150 == NULL){
    return NULL;
  }

  d150->code = malloc(sizeof(d150->code) * 4);
  if(d150->code == NULL){
    free(d150);
    return NULL;
  }
  
  return d150;
}

Dict151Response *newDict151Response(){
  Dict151Response *d151 = malloc(sizeof(d151));

  if(d151 == NULL){
    return NULL;
  }

  d151->code = malloc(sizeof(d151->code) * 4);
  if(d151->code == NULL){
    free(d151);
    return NULL;
  }

  d151->word = malloc(sizeof(d151->word));
  if(d151->word == NULL){
    free(d151->code);
    free(d151);
    return NULL;
  }

  d151->database = malloc(sizeof(d151->database));
  if(d151->database == NULL){
    free(d151->word);
    free(d151->code);
    free(d151);
    return NULL;
  }

  //I am not taking the database description

  d151->text = malloc(sizeof(d151->text));
  if(d151->text == NULL){
    free(d151->database);
    free(d151->word);
    free(d151->code);
    free(d151);
    return NULL;
  }
  
  return d151;
}

Dict151Response *dict_responses_parse(char *raw_dict_responses)
{
  char *response_save_ptr = NULL;
  for(char *response = strtok_r(raw_dict_responses, "\n", &response_save_ptr); response; response = strtok_r(NULL, "\n", &response_save_ptr)){
    printf("Next Parsing of %s\n", response);
    char *code = strtok(response, " ");
    printf("Code: %s\n", code);

    if(strcmp(code, "150") == 0){
      char *number = strtok(NULL, " ");
      strtok(NULL, " ");
      strtok(NULL, " ");

      int n = 0;
      for(char i = 0; number[i] != '\0'; i++){
        n += (number[i] - '0') * powInt(10, i);
      }

      Dict150Response *d150 = newDict150Response();
      d150->code = code;
      d150->number_of_definitions = n;

      printf("Complete 150 Parsing\n");
      continue;
    //  return d150;
    }else if(strcmp(code, "151") == 0){
      char *word = strtok(NULL, " ");
      char *db_name = strtok(NULL, " ");

      Dict151Response *d151 = newDict151Response();
      d151->code = code;
      d151->word = word;
      d151->database = db_name;

      return d151;
    }
  }

}
