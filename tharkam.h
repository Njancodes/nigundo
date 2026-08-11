typedef struct {
  bool match;
  bool help;
  char *strategy;
  char *word;
  char *database;
}args_t;

void arg_parse(int argc, char **argv, args_t *out_args);
