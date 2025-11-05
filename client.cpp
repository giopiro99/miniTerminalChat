/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpirozzi <gpirozzi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 11:46:57 by gpirozzi          #+#    #+#             */
/*   Updated: 2025/11/05 12:34:02 by gpirozzi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstring>
#include <pthread.h>
#include <sys/socket.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstdio>
#include <cstdlib>

void*    ft_reader(void* Socket)
{   
    char buffer[1024];

    int clientSocket = *(int *)Socket;
    while (1)
    {
        ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesRead <= 0)
        {
            std::cout << "Connessione chiusa" << std::endl;
            exit(0);
        }
        buffer[bytesRead] = '\0';
        std::cout << "Messaggio ricevuto: " << buffer << std::endl;
    }
    return (NULL);
}

int main()
{
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0)
    {
        perror("Error in socket()");
        return (-1);
    }
    int reuse = 1;
    setsockopt(clientSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    sockaddr_in    clientAddr;
    memset(&clientAddr, 0, sizeof(clientAddr));
    clientAddr.sin_family = AF_INET;
    clientAddr.sin_port = htons(55555);
    clientAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(clientSocket, (sockaddr *)&clientAddr, sizeof(clientAddr)) < 0)
    {
        perror("Unable to connect()");
        return (-2);
    }

    //Reader thread per non bloccare i messaggi
    pthread_t   reader;
    pthread_create(&reader, NULL, ft_reader, &clientSocket);

    //ciclo di scrittura del client verso l altro client
    std::string input;
    while (1)
    {
        if (std::getline(std::cin, input))
        {
            send(clientSocket, (void *)input.c_str(), input.length(), 0);
        }
    }
    pthread_join(reader, NULL);
    close(clientSocket);
}