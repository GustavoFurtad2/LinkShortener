#include <stdio.h>
#include "routes.h"

#define ROUTE_LEN 7 // 7 because the ID is formed by 6 alphanumeric characters, plus 1 because of the /
#define DATABASE_NAME_LEN 9 
#define TXT_SUFIX 4

CwebHttpResponse* handle_redirect(CwebHttpRequest* request) {

    if (strcmp(request->method, "GET") != 0) {

        return cweb_send_text("Method Not Allowed", 405);
    }

    if (strlen(request->route) > ROUTE_LEN) {

        return cweb_send_text("ID too big", 405);
    }

    char path[DATABASE_NAME_LEN + ROUTE_LEN + TXT_SUFIX + 1];
    
    strcpy(path, "database/");
    strcat(path, request->route);
    strcat(path, ".txt");

    char* url = dtw_load_string_file_content(path);

    if (url == NULL) {

        return cweb_send_text("Invalid ID", 405);
    }

    if (strncmp(url, "http://", 7) == 0 || strncmp(url, "https://", 8) == 0) {

        CwebHttpResponse* response = cweb_send_text("", 302);
        CwebHttpResponse_add_header(response, "Location", url);

        free(url);

        return response;
    }

    free(url);

    return cweb_send_text("Invalid URL", 405);
}