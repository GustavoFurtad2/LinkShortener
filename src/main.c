#include <stdio.h>
#include "./routes/routes.h"
#include "./routes/shorten.c"
#include "./routes/redirect.c"
#include "../libs/CWebStudioOne.c"

CwebHttpResponse* main_server(CwebHttpRequest* request) {

    if (strcmp(request->route, "/shorten") == 0) {
        return handle_shorten(request);
    }

    if (strlen(request->route) > 1) {
        return handle_redirect(request);
    }

    return cweb_send_text("Route not found", 404);
}

int main(void) {

    CwebServer server = newCwebSever(8080, main_server);

    CwebServer_start(&server);

    return 0;
}