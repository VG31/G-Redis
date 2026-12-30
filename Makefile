all: server client

server: server.cpp message.cpp request.cpp
	g++ -Wall server.cpp request.cpp io.cpp message.cpp -o server

client: client.cpp io.cpp query.cpp message.cpp
	g++ -Wall -Wextra -O2 client.cpp io.cpp query.cpp message.cpp -o client

clean:
	rm -f server client