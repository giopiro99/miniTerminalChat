/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpirozzi <gpirozzi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 15:44:38 by gpirozzi          #+#    #+#             */
/*   Updated: 2025/11/10 14:06:47 by gpirozzi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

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
#include "commandHandler.hpp"

# define MAX_CLIENT 1024

class	commandHandler;

class server
{
	private:
			int	port;
			int	_serverSocket;

			std::string serverName;

			std::vector<pollfd>	serverPoll;
	public:
			server( int, std::string );

			void	initSocket();
			void	makeSocketInListeningMode();
			void	initPollVector();
			void	runServer();
			void	addNewClient();

			std::vector<pollfd>&	getPollVector();
			int						getServerSocket() const;

			std::vector<pollfd>::iterator	readEndSend(std::vector<pollfd>::iterator it, char *buffer, size_t buffSize);

			friend	commandHandler;
			~server();
};

void ft_close_all_client(std::vector<pollfd> &clients);
void sigint_handler(int signum);

#endif