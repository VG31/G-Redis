all: server client

sever: server.cpp
	g++ -Wall -Wextra -O2 server.cpp -o server

client: client.cpp
	g++ -Wall -Wextra -O2 client.cpp -o client

clean:
	rm -f server client