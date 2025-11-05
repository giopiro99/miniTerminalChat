Mini Chat TCP (C++98)
A simple TCP client-server chat project written in C++98, using poll() for managing multiple connections on the server side and pthread for asynchronous message reception on the client side.
The project demonstrates the basics of TCP socket communication, synchronization, and non-blocking I/O.

🖥️ Features
Server
Handles two clients simultaneously (easily extendable to N using std::vector<pollfd>).
Receives messages from one client and forwards them to the other.
Displays the IP address and port of connected clients.
Uses poll() to monitor multiple sockets without blocking execution.

Client
Connects to the server via TCP.
Has a dedicated thread for receiving messages (pthread).
Allows sending messages from standard input (stdin).
Displays received messages in real time.

🧱 Architecture
The server acts as a bridge between the two clients:
everything received from one client is forwarded to the other.

🧩 Technologies Used
Language: C++98
Networking API: POSIX Socket API
Multiplexing: poll()
Threading: pthread
Standard Libraries:
<sys/socket.h>, <netinet/in.h>, <arpa/inet.h>, <unistd.h>, <poll.h>, <pthread.h>, <iostream>, <cstring>

⚙️ Compilation
Compile using c++ (C++98 + pthreads):
c++ -Wall -Wextra -Werror -std=c++98 server.cpp
c++ -Wall -Wextra -Werror -std=c++98 client.cpp   # Run twice in two different terminals

