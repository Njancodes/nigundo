#include <stdio.h>
#include <string.h>
#define BUF_SIZE 65536

int main(int argc, char *argv[]){

  char s[BUF_SIZE];
  char word[BUF_SIZE];
  char type;
  int synset_cnt;
  int p_cnt;
  int sense_cnt;
  int tagsense_cnt;
  int rem_cnt;
  char rem[BUF_SIZE];


  FILE *ifp = fopen("./dict/index.noun", "r");
  FILE *dfp = fopen("./dict/data.noun", "r");

  while(fgets(s, BUF_SIZE, ifp) != NULL){
    sscanf(s, "%s %c %d %d %n", &word, &type, &synset_cnt, &p_cnt, &rem_cnt);

    if(strcmp(argv[1], word) == 0){
      char p_symbols[p_cnt];

      for(int i = 0; i < p_cnt; i++){ 
        int temp;
        sscanf(s + rem_cnt, "%c %n", p_symbols + i, &temp);
        rem_cnt += temp;
      }

      long synset_offsets[synset_cnt];

      int temp;
      sscanf(s + rem_cnt,"%d %d %ld %n", &sense_cnt, &tagsense_cnt, synset_offsets, &temp);
      rem_cnt += temp;

      if(synset_cnt > 1){
        for(int i = 1; i < synset_cnt; i++){ 
          int temp;
          sscanf(s + rem_cnt, "%ld %n", synset_offsets + i, &temp);
          rem_cnt += temp;
        }
      }


      char meaning[BUF_SIZE];
      for(int i = 0; i < synset_cnt; i++){
        fseek(dfp, synset_offsets[i], SEEK_SET);
        fgets(meaning, BUF_SIZE, dfp);
        char *info = strtok(meaning, "|");
        char *gloss = strtok(NULL, "|");
        printf("%s",gloss);

      }      
    }
  }

  fclose(ifp);
}

