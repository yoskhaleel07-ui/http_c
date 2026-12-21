
#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

int main(void) {

    WSADATA wsa;
    struct addrinfo* res = NULL;
    struct addrinfo* head = NULL;

    char ip[INET6_ADDRSTRLEN];

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    int status = getaddrinfo(
        "ujapps.ju.edu.jo",
        NULL,
        NULL,
        &res
    );

    if (status != 0) {
        printf("getaddrinfo failed: %d\n", status);
        WSACleanup();
        return 1;
    }

    head = res;

    while (res != NULL) {

        void* addr;

        if (res->ai_family == AF_INET) {

            addr = &((struct sockaddr_in*)res->ai_addr)->sin_addr;

        }
        else if (res->ai_family == AF_INET6) {

            addr = &((struct sockaddr_in6*)res->ai_addr)->sin6_addr;

        }
        else {
            res = res->ai_next;
            continue;
        }

        if (inet_ntop(
            res->ai_family,
            addr,
            ip,
            sizeof(ip)
        ) != NULL) {

            printf("%s\n", ip);

        }

        res = res->ai_next;
    }

    freeaddrinfo(head);

    WSACleanup();

    return 0;
}
