#include <stdio.h>
#include <string.h>
#include "include/init.h"

int main(int argc, char* argv[]){
	if(argc > 1 && strcmp(argv[1], "init") == 0) lua_init();
	return 0;
}
