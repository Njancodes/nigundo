#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tharkam.h"

void arg_parse(int argc, char **argv, args_t *out_args){
  int i = 1;
  while(i < argc){
    if(argv[i][0] == '-'){
      char *keyword = strtok(argv[i], "-");
      if(strtok(NULL, "-") != NULL){
        printf("TERMINATE THE PROGRAM; ERROR IN FORMAT\n");
        return;
      }
      if(strcmp(keyword, "db") == 0){
        int db_parameter_size = 1;
        for(int j = 1; j <= db_parameter_size; j++){
          i += j;
          if(argv[i][0] == '-'){
            printf("TERMINATE THE PROGRAM; ERROR IN FORMAT\n");
            return;
          }
          out_args->database = argv[i];
        }
      }else if(strcmp(keyword, "m") == 0){
        out_args->match = true;
      }else if(strcmp(keyword, "h") == 0){
        out_args->help = true;
      }else if(strcmp(keyword, "strat") == 0){
        int strat_parameter_size = 1;
        for(int j = 1; j <= strat_parameter_size; j++){
          i += j;
          if(argv[i][0] == '-'){
            printf("TERMINATE THE PROGRAM; ERROR IN FORMAT\n");
            return;
          }
          out_args->strategy = argv[i];
        }
      }
    }else{
      out_args->word = argv[i];
    }

    i++;
  }
}
