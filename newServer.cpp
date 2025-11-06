/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   newServer.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpirozzi <gpirozzi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:20:29 by gpirozzi          #+#    #+#             */
/*   Updated: 2025/11/06 15:43:39 by gpirozzi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstring>
#include <sys/poll.h>
#include <sys/socket.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstdio>
#include <poll.h>
#include <vector>
#include <csignal>

int g_sigInt = 0;

static void ft_close_all_client(std::vector<pollfd> &clients)
{
    for (std::vector<pollfd>::iterator it = clients.begin(); it != clients.end(); ++it)
        close((*it).fd);
}

static void sigint_handler(int signum)
{
    if (signum == SIGINT)
    {
        g_sigInt = 130;
    }
}

int main()
{
    size_t  MAX_CLIENT = 1024;
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0)
    {
        perror("Error in socket()");
        return (-1);
    }

    // Rendo la porta subito riutilizzabile (SO_REUSEADDR), evitando il timeout TIME_WAIT del kernel
    int reuse = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    // Imposto nella struct sockaddr_in l’indirizzo IP e la porta su cui il server ascolterà
    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(55555);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    socklen_t   serverLen = sizeof(serverAddr);
    if (bind(serverSocket, (sockaddr *)&serverAddr, serverLen) < 0)
    {
        perror("Error in bind()");
        return (-2);
    }

    if (listen(serverSocket, 1024) < 0)
    {
        perror("Error in listen()");
        return (-3);
    }

    // Inizializzo il vettore di pollfd: il primo elemento monitora il socket del server (in ascolto di nuove connessioni)
    std::vector<pollfd> serverPoll(1);
    serverPoll.reserve(MAX_CLIENT + 1);

    serverPoll[0].fd = serverSocket;
    serverPoll[0].events = POLLIN;
    serverPoll[0].revents = 0;

    char    buffer[1024];
    memset(&buffer, 0, sizeof(buffer));
    signal(SIGINT, sigint_handler);

    while (1)
    {
        if (g_sigInt == 130)
            break ;

        // poll() attende eventi di lettura (POLLIN) su tutti i socket monitorati
        if (poll(serverPoll.data(), serverPoll.size(), -1) < 0)
        {
            if (errno == EINTR)
                continue;
            std::cout << "Error in poll()" << std::endl;
            break ;
        }

        //creo un nuovo canale di comunicazione tra il server e il client
        //il socket in modalita' listen rimarra' finche' il server non chiude la connesione
        std::vector<pollfd>::iterator   it;
        for (it = serverPoll.begin(); it != serverPoll.end(); it++)
        {
            if ((*it).revents & POLLIN)
            {
                //resetto revents per pulizia
                (*it).revents = 0;

                if ((*it).fd == serverSocket)
                {
                    int tmpFD =  accept(serverSocket, NULL, NULL);

                    //se rilevo l evento creo un nuovo socket di connessione tra client e server
                    if (serverPoll.size() < MAX_CLIENT)
                    {
                        pollfd  tmpStruct;
                        memset(&tmpStruct, 0, sizeof(tmpStruct));
                        tmpStruct.fd = tmpFD;
                        tmpStruct.events = POLLIN;
                        serverPoll.push_back(tmpStruct);
                    }
                    else
                    {
                        const char tmpbuffer[] = "Unable to connect you, too many requests";
                        send(tmpFD, tmpbuffer, sizeof(tmpbuffer), 0);
                        close(tmpFD);
                    }
                }
                else
                {
                    //leggo dal socket dove viene rilevato l evento
                    ssize_t bytesRead = recv((*it).fd, buffer, sizeof(buffer), 0);
                    if (bytesRead < 0)
                    {
                        perror("Error in recv()");
                        ft_close_all_client(serverPoll);
                        return (-4);
                    }
                    else if (bytesRead == 0)
                    {
                        //se il messaggio e' la fine della connessione chiudo quel socket e sposto l iteratore
                        std::cout << "connection closed with fd => " << (*it).fd << std::endl;
                        close((*it).fd);
                        it = serverPoll.erase(it);
                        if (it == serverPoll.end())
                            break ;
                        continue ;
                    }
                    else
                    {
                        //se e' un messaggio lo invio a tutti i client tranne a quello che l ha scritto
                        std::vector<pollfd>::iterator   it_sender = serverPoll.begin() + 1;
                        buffer[bytesRead] = '\0';
                        std::cout << "Smisto il messaggio " << buffer << std::endl;
                        while ((it_sender != serverPoll.end()))
                        {
                            if (it_sender == it)
                            {
                                //salto il socket di chi ha mandato il messaggio
                                it_sender++;
                                continue;
                            }
                            send((*it_sender).fd, buffer, bytesRead, 0);
                            it_sender++;
                        }
                    }  
                }
            }
        }
    }
    ft_close_all_client(serverPoll);
}