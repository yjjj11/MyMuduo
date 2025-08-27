all: client tcpepoll

# 客户端编译规则，添加头文件依赖
client: client.cpp InetAddress.cpp InetAddress.h
	g++ -g -o client client.cpp InetAddress.cpp

# 服务器编译规则，明确添加所有相关头文件
tcpepoll: tcpepoll.cpp InetAddress.cpp socket.cpp server_socket.cpp \
          socket.h server_socket.h InetAddress.h Epoll.cpp Channel.cpp
	g++ -g -o tcpepoll tcpepoll.cpp InetAddress.cpp socket.cpp server_socket.cpp Epoll.cpp Channel.cpp

clean:
	rm -f client tcpepoll