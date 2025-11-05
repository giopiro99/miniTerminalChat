# Mini Chat TCP (C++98)

Un semplice progetto di **chat client-server TCP** scritto in **C++98**, che utilizza `poll()` per la gestione delle connessioni multiple lato server e `pthread` per la ricezione asincrona dei messaggi lato client.  
Il progetto dimostra le basi della comunicazione **socket TCP**, la sincronizzazione e l'I/O non bloccante.

---

## Funzionalità

### Server
- Gestisce **due client** contemporaneamente (espandibile facilmente a N con `std::vector<pollfd>`).
- Riceve messaggi da un client e li inoltra all’altro.
- Mostra IP e porta dei client connessi.
- Utilizza `poll()` per monitorare più socket senza bloccare l’esecuzione.

### Client
- Si connette al server tramite TCP.
- Ha un **thread dedicato** per la ricezione dei messaggi (`pthread`).
- Permette di inviare messaggi da input standard (stdin).
- Mostra i messaggi ricevuti in tempo reale.

---

## Architettura

Il server funge da “ponte” tra i due client: tutto ciò che riceve da uno viene inoltrato all’altro.

---

## 🧩 Tecnologie usate

- **Linguaggio:** C++98  
- **API di rete:** POSIX Socket API  
- **Multiplexing:** `poll()`  
- **Threading:** `pthread`  
- **Librerie standard:** `<sys/socket.h>`, `<netinet/in.h>`, `<arpa/inet.h>`, `<unistd.h>`, `<poll.h>`, `<pthread.h>`, `<iostream>`, `<cstring>`

---

## ⚙️ Compilazione

Compila con `g++` (C++98 + pthreads):

```bash
c++ -Wall -Wextra -Werror -std=c++98 server.cpp
c++ -Wall -Wextra -Werror -std=c++98 client.cpp  => (Due volte, in due shell diverse)

