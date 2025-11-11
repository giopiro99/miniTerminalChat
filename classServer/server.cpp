/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpirozzi <gpirozzi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:20:29 by gpirozzi          #+#    #+#             */
/*   Updated: 2025/11/10 14:05:23 by gpirozzi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "server.hpp"
#include "commandHandler.hpp"
#include <csignal>
#include <stdexcept>
#include <vector>

int g_sigInt = 0;

void ft_close_all_client(std::vector<pollfd> &clients)
{
    for (std::vector<pollfd>::iterator it = clients.begin(); it != clients.end(); ++it)
        close((*it).fd);
}

void sigint_handler(int signum)
{
    if (signum == SIGINT)
    {
        g_sigInt = 130;
    }
}

server::server(int port, std::string serverName) : port(port), serverName(serverName), serverPoll(1)
{
}

void    server::initSocket()
{
    //creo il socket con protocollo TCP
    _serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverSocket < 0)
    {
        throw
            std::runtime_error("Error in socket()");
    }

    // Rendo la porta subito riutilizzabile (SO_REUSEADDR), evitando il timeout TIME_WAIT del kernel
    int reuse = 1;
    setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
}

void    server::makeSocketInListeningMode()
{
    // Imposto nella struct sockaddr_in l’indirizzo IP e la porta su cui il server ascolterà
    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = inet_addr(serverName.c_str());

    socklen_t   serverLen = sizeof(serverAddr);
    if (bind(_serverSocket, (sockaddr *)&serverAddr, serverLen) < 0)
    {
        throw std::runtime_error("Error in binding the socket");
    }

    if (listen(_serverSocket, 1024) < 0)
    {
        throw std::runtime_error("Error in listen()");
    }
}

void    server::initPollVector()
{
    // Inizializzo il vettore di pollfd: il primo elemento monitora il socket del server (in ascolto di nuove connessioni)
    serverPoll.resize(1);
    serverPoll.reserve(MAX_CLIENT + 1);

    serverPoll[0].fd = _serverSocket;
    serverPoll[0].events = POLLIN;
    serverPoll[0].revents = 0;
}

void    server::addNewClient()
{
    //se rilevo l evento creo un nuovo socket di connessione tra client e server
    int tmpFD =  accept(getServerSocket(), NULL, NULL);
    if (tmpFD < 0)
    {
        std::cerr << "Error in accepting the connection" << std::endl;
    }
    else if (getPollVector().size() < MAX_CLIENT)
    {
        pollfd  tmpStruct;
        memset(&tmpStruct, 0, sizeof(tmpStruct));
        tmpStruct.fd = tmpFD;
        tmpStruct.events = POLLIN;
        getPollVector().push_back(tmpStruct);
    }
    else
    {
        const char tmpbuffer[] = "Unable to connect you, too many requests";
        send(tmpFD, tmpbuffer, sizeof(tmpbuffer), 0);
        close(tmpFD);
    }
}

std::vector<pollfd>::iterator    server::readEndSend(std::vector<pollfd>::iterator it, char *buffer, size_t buffSize)
{
    //leggo dal socket dove viene rilevato l evento
    ssize_t bytesRead = recv((*it).fd, buffer, buffSize, 0);
    if (bytesRead <= 0)
    {
        //se il messaggio e' la fine della connessione chiudo quel socket e sposto l iteratore
        std::cout << "connection closed with fd => " << (*it).fd << std::endl;
        close((*it).fd);
        return (getPollVector().erase(it));
    }
    else
    {
        //se e' un messaggio lo invio a tutti i client tranne a quello che l ha scritto
        std::vector<pollfd>::iterator   it_sender = getPollVector().begin() + 1;
        buffer[bytesRead] = '\0';
        std::cout << "Smisto il messaggio " << buffer << std::endl;
        while ((it_sender != getPollVector().end()))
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
        return it;
    }
}

void    server::runServer()
{
    char    buffer[1024];
    memset(&buffer, 0, sizeof(buffer));
    signal(SIGINT, sigint_handler);
    signal(SIGQUIT, SIG_IGN);
    while (1)
    {
        if (g_sigInt == 130)
            break ;
        // poll() attende eventi di lettura (POLLIN) su tutti i socket monitorati
        if (poll(getPollVector().data(), getPollVector().size(), -1) < 0)
        {
            if (errno == EINTR)
                throw std::runtime_error("EITR error in poll()");
            throw std::runtime_error("Error in poll()");
        }
        //creo un nuovo canale di comunicazione tra il server e il client
        //il socket in modalita' listen rimarra' finche' il server non chiude la connesione
        std::vector<pollfd>::iterator   it;
        for (it = getPollVector().begin(); it != getPollVector().end(); it++)
        {
            if ((*it).revents & POLLIN)
            {
                //resetto revents per pulizia
                (*it).revents = 0;
                if ((*it).fd == getServerSocket())
                {
                    addNewClient();
                }
                else
                {
                    it = readEndSend(it, buffer, sizeof(buffer));
                    if (it == getPollVector().end())
                        break ;
                    continue;
                }
            }
        }
    }
}

std::vector<pollfd>&	server::getPollVector()
{
    return (serverPoll);
}

int server::getServerSocket() const
{
    return (_serverSocket);
}
server::~server()
{
}