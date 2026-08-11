build_and_run: client.c samsarika.c tharkam.c dict_response_parser.c thuna.c
	cc client.c samsarika.c tharkam.c dict_response_parser.c thuna.c
	./a.out $(ARGS)

build: client.c samsarika.c tharkam.c dict_response_parser.c thuna.c
	cc client.c samsarika.c tharkam.c dict_response_parser.c thuna.c 
