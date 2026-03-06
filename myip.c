#include "fcgi_stdio.h" /* fcgi library; put it first*/

#include <stdlib.h>

void initialize(void)
{
}

int main(void)
{
    /* Initialization. */  
    initialize();

    /* Response loop. */
    while (FCGI_Accept() >= 0)   {

        char *ip = getenv("REMOTE_ADDR");
        if (ip) {
            printf("Content-type: text/plain\r\n\r\n%s\n", ip);
        } else {
            printf("Content-type: text/plain\r\n\r\n");
        }
    }
}

