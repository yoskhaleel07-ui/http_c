#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>

#pragma comment(lib, "Ws2_32.lib")
#define DEFAULT_PORT "27015"

int main(void) {
    int iResult;
    WSADATA wsadata;
    struct addrinfo *result = NULL, *ptr = NULL, hints;
    SOCKET ServSocket = INVALID_SOCKET;

    // this script binds to a port:
    iResult = WSAStartup(MAKEWORD(2,2), &wsadata);
    if (iResult != 0 ) {
        printf("WSA Startup failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    ZeroMemory(&hints, sizeof (hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    iResult = getaddrinfo(NULL, DEFAULT_PORT, &hints, &result);
    if (iResult != 0) {
        printf("getaddrinfo failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    ServSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (ServSocket == INVALID_SOCKET) {
    printf("Error at socket(): %ld\n", WSAGetLastError());
    freeaddrinfo(result);
    WSACleanup();
    return 1;
    }

    iResult = bind( ServSocket, result->ai_addr, (int)result->ai_addrlen);
    if (iResult == SOCKET_ERROR) {
        printf("bind failed with error: %d\n", WSAGetLastError());
        freeaddrinfo(result);
        closesocket(ServSocket);
        WSACleanup();
        return 1;
    }

    freeaddrinfo(result);
}