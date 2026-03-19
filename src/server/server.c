#include <fcgiapp.h>
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    if (FCGX_Init() != 0) {
        fprintf(stderr, "FCGX_Init failed\n");
        return 1;
    }

    FCGX_Request req;

    if (FCGX_InitRequest(&req, 0, 0) != 0) {
        fprintf(stderr, "FCGX_InitRequest failed\n");
        return 1;
    }

    while (FCGX_Accept_r(&req) >= 0) {
        FCGX_FPrintF(req.out,
                     "Content-Type: text/html\r\n"
                     "\r\n");

        FCGX_FPrintF(req.out,
                     "<!doctype html>\n"
                     "<html><head><title>Hello</title></head>"
                     "<body><h1>Hello, World!</h1></body></html>\n");

        FCGX_Finish_r(&req);
    }

    return 0;
}