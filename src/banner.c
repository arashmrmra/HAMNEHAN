
#include "banner.h"
#include "version.h"
#include "platform.h"

void banner(void)
{
    platform_write("This is HAMNEHAN\n");
    platform_write("HAMNEHAN " HAMNEHAN_VERSION "\n");
    platform_write("\n");
}
