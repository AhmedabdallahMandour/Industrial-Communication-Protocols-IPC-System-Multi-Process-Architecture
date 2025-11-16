#ifndef MODBUS_TCPIP_SERVER
#define MODBUS_TCPIP_SERVER
#include <iostream>

#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <unordered_map>
#include <string>
#include <regex>
#include <future>
#include "libmodbus/modbus.h"
#include <chrono>
#include <signal.h>

#include <ws2tcpip.h>

#define NB_CONNECTION 2

using namespace std;

std::mutex cout_mutex;



static modbus_t* ctx = NULL;
static modbus_mapping_t* mb_mapping;

static int server_socket = -1;


void run_server(int port) {
	modbus_t* ctx;
	modbus_mapping_t* mb_mapping;
	int server_socket;
	int client_socket;
	uint8_t query[MODBUS_TCP_MAX_ADU_LENGTH];

	ctx = modbus_new_tcp("0.0.0.0", port);
	if (ctx == nullptr) {
		std::lock_guard<std::mutex> guard(cout_mutex);
		std::cerr << "Unable to allocate libmodbus context\n";
		return;
	}

	mb_mapping = modbus_mapping_new_start_address(0, 0, 0, 0, 0, 100, 0, 0);
	if (mb_mapping == nullptr) {
		std::lock_guard<std::mutex> guard(cout_mutex);
		std::cerr << "Failed to allocate the mapping\n";
		modbus_free(ctx);
		return;
	}

	server_socket = modbus_tcp_listen(ctx, 1);
	if (server_socket == -1) {
		std::lock_guard<std::mutex> guard(cout_mutex);
		std::cerr << "Unable to listen to the TCP connection\n";
		modbus_mapping_free(mb_mapping);
		modbus_free(ctx);
		return;
	}

	{
		std::lock_guard<std::mutex> guard(cout_mutex);
		std::cout << "Modbus server listening on port " << port << std::endl;
	}

	client_socket = modbus_tcp_accept(ctx, &server_socket);
	if (client_socket == -1) {
		std::lock_guard<std::mutex> guard(cout_mutex);
		std::cerr << "Connection closed or error occurred\n";
	}
	while (true) {
		int rc = modbus_receive(ctx, query);
		if (rc > 0) {
			modbus_reply(ctx, query, rc, mb_mapping);
		}
		else if (rc == -1) {
			std::lock_guard<std::mutex> guard(cout_mutex);
			std::cerr << "Connection closed or error occurred\n";
			break;
		}
	}

	closesocket(server_socket);
	closesocket(client_socket);
	modbus_mapping_free(mb_mapping);
	modbus_free(ctx);
}
static void close_sigint(int dummy)
{
	if (server_socket != -1) {
		closesocket(server_socket);
	}
	modbus_free(ctx);
	modbus_mapping_free(mb_mapping);

	exit(dummy);
}
int run_server_multi_clients(int port) {
    uint8_t query[MODBUS_TCP_MAX_ADU_LENGTH];
    int master_socket;
    int rc;
    fd_set refset;
    fd_set rdset;
    /* Maximum file descriptor number */
    int fdmax;

    ctx = modbus_new_tcp("0.0.0.0", port);

    mb_mapping = modbus_mapping_new(MODBUS_MAX_READ_BITS, 0, MODBUS_MAX_READ_REGISTERS, 0);
    if (mb_mapping == NULL) {
        fprintf(stderr, "Failed to allocate the mapping: %s\n", modbus_strerror(errno));
        modbus_free(ctx);
        return -1;
    }

    server_socket = modbus_tcp_listen(ctx, NB_CONNECTION);
    if (server_socket == -1) {
        fprintf(stderr, "Unable to listen TCP connection\n");
        modbus_free(ctx);
        return -1;
    }

    signal(SIGINT, close_sigint);

    /* Clear the reference set of socket */
    FD_ZERO(&refset);
    /* Add the server socket */
    FD_SET(server_socket, &refset);

    /* Keep track of the max file descriptor */
    fdmax = server_socket;
    char ip_str[INET_ADDRSTRLEN];
    for (;;) {
        rdset = refset;
        if (select(fdmax + 1, &rdset, NULL, NULL, NULL) == -1) {
            perror("Server select() failure.");
            close_sigint(1);
        }

        /* Run through the existing connections looking for data to be
         * read */
        for (master_socket = 0; master_socket <= fdmax; master_socket++) {

            if (!FD_ISSET(master_socket, &rdset)) {
                continue;
            }

            if (master_socket == server_socket) {
                /* A client is asking a new connection */
                socklen_t addrlen;
                struct sockaddr_in clientaddr;
                int newfd;

                /* Handle new connections */
                addrlen = sizeof(clientaddr);
                memset(&clientaddr, 0, sizeof(clientaddr));
                newfd = accept(server_socket, (struct sockaddr*)&clientaddr, &addrlen);
                if (newfd == -1) {
                    perror("Server accept() error");
                }
                else {
                    FD_SET(newfd, &refset);

                    if (newfd > fdmax) {
                        /* Keep track of the maximum */
                        fdmax = newfd;
                    }
                    printf("New connection from %s:%d on socket %d\n",
                        inet_ntop(AF_INET, &(clientaddr.sin_addr), ip_str, INET_ADDRSTRLEN),
                        ntohs(clientaddr.sin_port),
                        newfd);
                }
            }
            else {
                modbus_set_socket(ctx, master_socket);
                rc = modbus_receive(ctx, query);
                if (rc > 0) {
                    modbus_reply(ctx, query, rc, mb_mapping);
                }
                else if (rc == -1) {
                    /* This example server in ended on connection closing or
                     * any errors. */
                    printf("Connection closed on socket %d\n", master_socket);
                    closesocket(master_socket);

                    /* Remove from reference set */
                    FD_CLR(master_socket, &refset);

                    if (master_socket == fdmax) {
                        fdmax--;
                    }
                }
            }
        }
    }
}



#endif // !MODBUS_TCPIP_SERVER

