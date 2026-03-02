#include <libwebsockets.h>
#include <string.h>
#include <stdio.h>

static int callback_echo(struct lws *wsi, enum lws_callback_reasons reason,
                         void *user, void *in, size_t len) {
    switch (reason) {
        case LWS_CALLBACK_ESTABLISHED:
            printf("--- [LOG]: Cliente conectado exitosamente ---\n");
            break;
        case LWS_CALLBACK_RECEIVE:
            printf("--- [LOG]: Recibido: %s ---\n", (char *)in);
            lws_write(wsi, in, len, LWS_WRITE_TEXT);
            break;
        case LWS_CALLBACK_CLOSED:
            printf("--- [LOG]: Conexión cerrada ---\n");
            break;
    }
    return 0;
}

static struct lws_protocols protocols[] = {
    { "http", lws_callback_http_dummy, 0, 0 },
    { "my-protocol", callback_echo, 0, 1024 },
    { NULL, NULL, 0, 0 }
};
int main() {
    // ACTIVAR LOGS DE ERROR Y AVISOS
    lws_set_log_level(LLL_ERR | LLL_WARN | LLL_NOTICE, NULL);

    struct lws_context_creation_info info;
    memset(&info, 0, sizeof(info));

    info.port = 8080;
    info.protocols = protocols;
    info.gid = -1;
    info.uid = -1;

    struct lws_context *context = lws_create_context(&info);
    if (!context) {
        fprintf(stderr, "ERROR: No se pudo crear el contexto de libwebsockets\n");
        return 1;
    }

    printf("Servidor escuchando en puerto 8080...\n");

    while (1) {
        lws_service(context, 50);
    }

    lws_context_destroy(context);
    return 0;
}