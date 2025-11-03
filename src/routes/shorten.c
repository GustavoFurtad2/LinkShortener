#include <stdio.h>
#include "id.c"
#include "routes.h"

#define MAX_URL_LENGTH 4095
#define MAX_BODY_SIZE 1048576 // 1 MB
#define ID_LEN 6 // 6 because the ID is formed by 6 alphanumeric characters
#define DATABASE_NAME_LEN 9
#define TXT_SUFIX 4

CwebHttpResponse* handle_shorten(CwebHttpRequest* request) {

    if (strcmp(request->method, "POST") != 0) {

        return cweb_send_text("Method Not Allowed", 405);
    }

    unsigned char* body = CwebHttpRequest_read_content(request, MAX_BODY_SIZE);

    if (body == NULL) {
        return cweb_send_text("Empty body", 400);
    }

    cJSON* root = cJSON_Parse((const char*) body);

    if (root == NULL) {

        const char* err = cJSON_GetErrorPtr();

        if (err) {
            printf("JSON parse error before: %s\n", err);
        }

        free(body);

        return cweb_send_text("Invalid JSON", 500);
    }

    cJSON* urlItem = cJSON_GetObjectItemCaseSensitive(root, "url");

    if (!cJSON_IsString(urlItem) || (urlItem->valuestring == NULL)) {
        
        cJSON_Delete(root);

        free(body);

        return cweb_send_text("Missing or invalid url", 400);
    }

    size_t urlLength = strlen(urlItem->valuestring);

    if (urlLength == 0) {

        cJSON_Delete(root);

        free(body);

        return cweb_send_text("Url field cannot be empty", 400);
    }

    if (urlLength > MAX_URL_LENGTH) {

        cJSON_Delete(root);

        free(body);

        return cweb_send_text("Url field too long", 400);
    }

    if (strncmp(urlItem->valuestring, "http://", 7) == 0 || strncmp(urlItem->valuestring, "https://", 8) == 0) {

        char path[DATABASE_NAME_LEN + ID_LEN + TXT_SUFIX + 1];
        char* id = NULL;

        bool sucess = false;

        for (int i = 0; i < 8; i++) {

            char* tempID = generateRandomID();

            if (!tempID) {

                break;
            }
        
            path[0] = '\0';
            strcpy(path, "database/");
            strcat(path, tempID);
            strcat(path, ".txt");

            char* existing = dtw_load_string_file_content(path);

            if (existing == NULL) {

                id = tempID;
                sucess = true;

                break;
            }

            free(existing);
            free(tempID);
        }

        if (!sucess) {

            if (id) {
                free(id);
            }

            return cweb_send_text("Failed attempt to create short link", 400);
        }

        dtw_write_string_file_content(path, (unsigned char*) urlItem->valuestring);  
        
        cJSON_Delete(root);

        free(body);

        char shortUrl[MAX_URL_LENGTH];
        
        shortUrl[0] = '\0';

        const char* host = CwebHttpRequest_get_header(request, "Host");

        if (host == NULL) {

            host = "localhost:8080";
        }

        strcpy(shortUrl, "http://");
        strcat(shortUrl, host);

        if (shortUrl[strlen(shortUrl) - 1] != '/') {
            strcat(shortUrl, "/");
        }

        strcat(shortUrl, id);

        cJSON* responseJson =  cJSON_CreateObject();
        cJSON_AddStringToObject(responseJson, "shortUrl", shortUrl);
        cJSON_AddStringToObject(responseJson, "shortID", id);

        char* responseStr = cJSON_PrintUnformatted(responseJson);

        CwebHttpResponse* response = cweb_send_text(responseStr, 201);
        CwebHttpResponse_add_header(response, "Content-Type", "application/json");

        free(responseStr);
        cJSON_Delete(responseJson);

        return response;
    }

    cJSON_Delete(root);

    free(body);

    return cweb_send_text("Invalid Url", 400);
}
