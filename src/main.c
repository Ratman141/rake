#include <sodium.h>
#include "include/error.h"
#include "include/command.h"
#include "include/build.h"
#include "include/hash.h"
#include "include/executor.h"

int main(int argc, char* argv[]) {
	if(sodium_init() < 0){
		error("Libsodium could not be initialized");
		return 1;
	}
	command_parser(argc, argv);
	arg_parser(argc, argv);
	execute();

	return 0;
}
