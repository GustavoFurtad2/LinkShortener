#ifndef ROUTES_H
#define ROUTES_H

#include <string.h>
#include "../../libs/cJSON.c"
#include "../../libs/doTheWorld.c"
#include "../../libs/CWebStudioOne.c"

CwebHttpResponse* handle_shorten(CwebHttpRequest* request);
CwebHttpResponse* handle_redirect(CwebHttpRequest* request);

#endif