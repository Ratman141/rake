#include <sodium.h>
#include "include/error.h"
#include "include/command.h"
#include "include/build.h"
#include "include/hash.h"

int main(int argc, char* argv[]) {
	if(sodium_init() < 0){
		error("Libsodium could not be initialized");
		return 1;
	}
	//command_parser(argc, argv);
	//arg_parser(argc, argv);
	//create_build_directory();
	unsigned char hash[crypto_hash_sha256_BYTES];
	hash_file("xyz", hash);

	return 0;
}
