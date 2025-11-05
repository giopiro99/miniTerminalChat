/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpirozzi <gpirozzi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 10:53:27 by gpirozzi          #+#    #+#             */
/*   Updated: 2025/11/05 12:23:45 by gpirozzi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstring>
#include <sys/socket.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <poll.h>

int main()
{
    //inizializzo il socket per usare il protocollo TCP
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1)
    {
        perror("Socket() error");
        return (-1);
    }
    int reuse = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    //binding del socket
    // Associa l'indirizzo IP e la porta locale al socket
    //inizializzo la struttura e la riempio con i dati del socket
    sockaddr_in    serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(55555);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    //binding del socket
    if (bind(serverSocket, (const sockaddr*)&serverAddress, sizeof(serverAddress)) < 0)
    {
        close(serverSocket);
        perror("Error in bind()");
        return (-2);
    }
    
    //metto il socket in listening mode
    if (listen(serverSocket, 1024) < 0)
    {
        close(serverSocket);
        perror("Error in listen()");
        return (-3);
    }

    sockaddr_in    client1Data;
    sockaddr_in    client2Data;

    //ottengo i due socket di comunicazione dal kernel
    socklen_t   socketLen = sizeof(serverAddress);
    socklen_t   socketClient1Len = sizeof(client1Data);
    socklen_t   socketClient2Len = sizeof(client2Data);

    int communicationSocket = accept(serverSocket, (sockaddr *)&client1Data, &socketClient1Len);
    int communicationSocket2 = accept(serverSocket, (sockaddr *)&client2Data, &socketClient1Len);
    
    //stampo le info ottenute da accept su gli host che si sono connessi
    std::cout << "Client1 ip: "<< inet_ntoa(client1Data.sin_addr) << std::endl;
    std::cout << "Client2 ip: "<< inet_ntoa(client2Data.sin_addr) << std::endl;

    std::cout << "Client1 Port: "<< client1Data.sin_port << std::endl;
    std::cout << "Client2 Port: "<< client2Data.sin_port << std::endl;

    
    //buffer per i messaggi ricevuti
    char    recived[1024];
    
    while (1)
    {
        // Inizializzo la struct pollfd per monitorare entrambi i socket
        // POLLIN segnala che il socket ha dati pronti per la lettura

        pollfd  fdsPoll[2];
        fdsPoll[0].fd = communicationSocket;
        fdsPoll[0].events = POLLIN;
        fdsPoll[1].fd = communicationSocket2;
        fdsPoll[1].events = POLLIN;
        poll(fdsPoll, 2, -1);

        //Se arriva qualcosa in input su FD[0] leggo e invio all altro client
        if (fdsPoll[0].revents & POLLIN)
        {
            ssize_t bytesRead = recv(communicationSocket, recived, sizeof(recived), 0);
            if (bytesRead <= 0)
            {
                std::cout << "Connessione chiusa" << std::endl;
                break;
            }
            else
            {
                recived[bytesRead] = '\0';
                std::cout << recived << std::endl;
                send(communicationSocket2, recived, bytesRead, 0);
            }
        }
        //Se arriva qualcosa in input su FD[1] leggo e invio all altro client
        if (fdsPoll[1].revents & POLLIN)
        {
            ssize_t bytesRead = recv(communicationSocket2, recived, sizeof(recived), 0);
            if (bytesRead <= 0)
            {
                std::cout << "Connessione chiusa" << std::endl;
                break;
            }
            else
            {
                recived[bytesRead] = '\0';
                std::cout << recived << std::endl;
                send(communicationSocket, recived, bytesRead, 0);
            }
        }
    }
    close(communicationSocket);
    close(communicationSocket2);
    close(serverSocket);
    return (0);
}