#include "app.h"

int main(void)
{
    AppContext ctx;

    appInit(&ctx);
    appRun(&ctx);
    appShutdown(&ctx);
    return 0;
}
