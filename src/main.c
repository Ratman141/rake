#include "include/command.h"
#include "include/build.h"

int main(int argc, char* argv[]) {
	command_parser(argc, argv);
	arg_parser(argc, argv);
	//create_build_directory();
	return 0;
}
