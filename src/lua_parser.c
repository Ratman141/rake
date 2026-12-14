#include <stdio.h>
#include "include/error.h"
#include "include/lua_parser.h"

char lua_base[] = 
	"--Rake Config\n"
	"project = {\n"
	"\tname = \"My Project\",\n"
	"\tversion = \"1.0.0\",\n"
	"\ttype = \"executable\",\n"
	"\tplatform = \"linux\",\n"
	"\tarch = \"x86_64\"\n"
	"}\n"
	"language = {\n"
	"\tlanguage = \"C\",\n"
	"\tstandard = \"C11\",\n"
	"\tcompiler = \"clang\"\n"
	"}\n"
	"build = {\n"
	"\tprofile = \"release\",\n"
	"\toutput = \"a.out\",\n"
	"\tdirectory = \"build/\",\n"
	"\texclude = nil\n"
	"}\n"
	"profiles = {\n"
	"\tdebug = {\n"
	"\t\twarnings = {\"-Wall\", \"-Wextra\", \"-Wpedantic\"},\n"
	"\t\toptimization = \"-O0\",\n"
	"\t\tdebug_symbols = true\n"
	"\t},\n"
	"\trelease = {\n"
	"\t\twarnings = {\"-Wall\", \"-Wextra\"},\n"
	"\t\toptimization = \"-O2\",\n"
	"\t\tdebug_symbols = false\n"
	"\t}\n"
	"}\n"
	"paths = {\n"
	"\tmain = \"src/main.c\",\n"
	"\tsource = \"src/\",\n"
	"\tinclude = \"src/include/\"\n"
	"}\n"
	"lib = {}\n"
	"dependencies = {}";

void lua_init() {
	FILE* init;
	init = fopen("build.config.lua", "w");
	if(init == NULL) {
		error("Could not open build.config.lua");
	}
	fputs(lua_base, init);
	fclose(init);
}