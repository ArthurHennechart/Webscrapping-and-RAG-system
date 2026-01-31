TARGET = rag_system

CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude -g
LDFLAGS = -lm

SRC_DIR = src
OBJ_DIR = build
BIN_DIR = bin
INC_DIR = include

# Tous les fichiers source
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Headers 
HEADERS = $(wildcard $(INC_DIR)/*.h)

all: $(BIN_DIR)/$(TARGET)

$(BIN_DIR)/$(TARGET): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)
	@echo " Compilation réussie: $(BIN_DIR)/$(TARGET)"

# Recompiler si les headers changent
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	@echo " Fichiers objets supprimés"

fclean: clean
	rm -rf $(BIN_DIR)
	@echo " Nettoyage complet"

re: fclean all

run: all
	./$(BIN_DIR)/$(TARGET)

.PHONY: all clean fclean re run