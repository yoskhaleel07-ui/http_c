#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#pragma comment(lib, "Ws2_32.lib")
#define DEFAULT_PORT "27015"
#define DEFAULT_BUFLEN 4096

const char* hardcoded_response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/plain\r\n"
    "Content-Length: 62\r\n"
    "Connection: close\r\n"
    "\r\n"
    "use \\h to  start receiving the top secret calico cat pictures!";

const char* not_found_response =
    "HTTP/1.1 404 Not Found\r\n"
    "Content-Type: text/plain\r\n"
    "Content-Length: 9\r\n"
    "Connection: close\r\n"
    "\r\n"
    "Not Found";

const char* response(char path[]) {
    // path starts with /:
    if (path[0] == '/') {
        path++;
    }

    // No path supplied: send the hardcoded message
    if (path[0] == '\0') {
        return hardcoded_response;
    }

    // Path given: check whether it exists on this machine
    struct _stat st;
    if (_stat(path, &st) == 0) {
        // The file exists, but serving it isn't implemented yet
    }

    return not_found_response;
}

int main(void) {
    int iResult;
    WSADATA wsadata;
    struct addrinfo *result = NULL, *ptr = NULL, hints;
    SOCKET ServSocket = INVALID_SOCKET;
    SOCKET ClientSocket = INVALID_SOCKET;

    // this script binds to a port:
    iResult = WSAStartup(MAKEWORD(2,2), &wsadata);
    if (iResult != 0 ) {
        printf("WSA Startup failed: %d\n", iResult);
        WSACleanup();
        return 1;
    }

    // dynamic address allocation from windows itself:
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
    if ( listen( ServSocket, SOMAXCONN ) == SOCKET_ERROR ) {
    printf( "Listen failed with error: %ld\n", WSAGetLastError() );
    closesocket(ServSocket);
    WSACleanup();
    return 1;
    }

    for(;;) {
    
        ClientSocket = accept(ServSocket, NULL, NULL);
        if (ClientSocket == INVALID_SOCKET) {
            printf("accept failed: %d\n", WSAGetLastError());
            closesocket(ServSocket);
            WSACleanup();
            break;
        }

        char buffer[4096];
        int bytesReceived = recv(
            ClientSocket,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        char method[16];
        char url_path[128];
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            if (sscanf(buffer, "%15s %127s", method, url_path) == 2) {
                printf("Method: %s\n", method);
                
                const char* response_to_be_sent = response(url_path);
                send(ClientSocket, response_to_be_sent, strlen(response_to_be_sent), 0);
            }
        }

        closesocket(ClientSocket);
    }

    return 0;
}