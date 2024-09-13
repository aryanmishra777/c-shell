#include "iman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <ctype.h>

#define MAX_RESPONSE_SIZE 1000000  // Increased size
#define BUFFER_SIZE 4096  // Increased buffer size

void remove_html_tags(char *html) {
    int in_tag = 0;
    char *src = html, *dst = html;

    while (*src) {
        if (*src == '<') {
            in_tag = 1;
        } else if (*src == '>') {
            in_tag = 0;
        } else if (!in_tag) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

void iman(char *command) {
    const char *host = "man.he.net";
    
    // Trim leading whitespace
    while(isspace((unsigned char)*command)) command++;

    printf("Fetching man page for: %s\n", command);  // Debug output

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        return;
    }

    // Resolve the host
    struct hostent *he = gethostbyname(host);
    if (he == NULL) {
        herror("gethostbyname failed");
        close(sock);
        return;
    }

    // Set up the server address structure
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    memcpy(&server_addr.sin_addr, he->h_addr_list[0], he->h_length);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        return;
    }

    // Prepare the HTTP GET request
    char request[BUFFER_SIZE];
    snprintf(request, sizeof(request),
             "GET /?topic=%s&section=all HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n\r\n",
             command, host);

    printf("Sending request:\n%s\n", request);  // Debug output

    // Send the request
    if (send(sock, request, strlen(request), 0) < 0) {
        perror("Send failed");
        close(sock);
        return;
    }

    // Receive the response
    char response[MAX_RESPONSE_SIZE] = {0};
    int total_bytes = 0;
    int bytes_received;
    while ((bytes_received = recv(sock, response + total_bytes, BUFFER_SIZE, 0)) > 0) {
        total_bytes += bytes_received;
        if (total_bytes >= MAX_RESPONSE_SIZE - 1) {
            break;
        }
    }

    // Close the socket
    close(sock);

    printf("Received %d bytes\n", total_bytes);  // Debug output

    // Find the start of the content (after the headers)
    char *content_start = strstr(response, "\r\n\r\n");
    if (content_start) {
        content_start += 4; // Move past the \r\n\r\n

        // Remove HTML tags
        remove_html_tags(content_start);

        // Convert HTML entities
        char *src = content_start, *dst = content_start;
        while (*src) {
            if (*src == '&' && *(src+1) == 'l' && *(src+2) == 't' && *(src+3) == ';') {
                *dst++ = '<';
                src += 4;
            } else if (*src == '&' && *(src+1) == 'g' && *(src+2) == 't' && *(src+3) == ';') {
                *dst++ = '>';
                src += 4;
            } else {
                *dst++ = *src++;
            }
        }
        *dst = '\0';

        // Print the content
        printf("Man page content for %s:\n%s\n", command, content_start);
    } else {
        printf("No content found for: %s\n", command);
        printf("Raw response:\n%s\n", response);  // Debug output
    }
}