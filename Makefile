##
## EPITECH PROJECT, 2024
## Jetpack
## File description:
## Makefile
##

NAME_SERVER	=	jetpack_server
NAME_CLIENT	=	jetpack_client

SERVER_SRC	=	Server/server.cpp	\
				Server/run_server.cpp	\
				Server/gest_clients_data.cpp	\
				Server/manages_jetpack.cpp	\
				Server/collision.cpp	\
				Server/gest_messages.cpp	\

CLIENT_SRC	=	Client/client.cpp	\
				Client/setup_client.cpp	\
				Client/network.cpp	\
				Client/manage_data.cpp	\
				Client/Jeu/main_menu.cpp	\
				Client/Jeu/run_jetpack.cpp	\
				Client/Jeu/setup_sprites.cpp	\
				Client/Jeu/update.cpp	\
				Client/Jeu/elements.cpp	\
				Client/Jeu/game_over.cpp 	\

SERVER_OBJ	=	$(SERVER_SRC:.cpp=.o)
CLIENT_OBJ	=	$(CLIENT_SRC:.cpp=.o)

CXXFLAGS	=	-W -Wall -Wextra -I./include -std=c++17
SFMLFLAGS	=	-lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
TESTFLAGS	=	-lcriterion -pthread

TEST_SRC	=	tests/test_player_info.cpp \
				tests/test_server_functions.cpp \
				Server/collision.cpp \
				Server/gest_clients_data.cpp \
				Server/gest_messages.cpp \
				Server/manages_jetpack.cpp \
				Server/run_server.cpp

all: server client

server:
		g++ -o $(NAME_SERVER) $(SERVER_SRC) $(CXXFLAGS)

client:
		g++ -o $(NAME_CLIENT) $(CLIENT_SRC) $(CXXFLAGS) $(SFMLFLAGS) -lpthread

unit_tests:
		g++ -o unit_tests $(TEST_SRC) $(CXXFLAGS) $(TESTFLAGS) --coverage

tests_run: fclean unit_tests
		./unit_tests

clean:
		rm -f $(SERVER_OBJ)
		rm -f $(CLIENT_OBJ)

fclean:	clean
		rm -f $(NAME_SERVER)
		rm -f $(NAME_CLIENT)
		rm -f unit_tests
		rm -f *.gcno
		rm -f *.gcda

re:	fclean all

.PHONY:	all server client clean fclean re tests_run
