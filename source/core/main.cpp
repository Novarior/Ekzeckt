#define JSON_ImplicitConversions 0
#include "Core.h"


int main(int argc, char** argv) {
	// actually im not sure whaat we can safety use argv[0]
	// for getting path where application was running
	appfn::PathTool::initialise();
	appfn::Logger::logStatic("\n=====================\n=====================\n=====================", "main.cpp");
	{
		Core mc;
		mc.run();
	}
	appfn::Logger::destroy(); // Flush all remaining logs and cleanup
	return EXIT_SUCCESS;
}
