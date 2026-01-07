#include <3ds.h>
#include "smb/smb.hpp"

int main(int argc, char* argv[]) {
    SMB smb;
    smb.mainLoop();
    return 0;
}
