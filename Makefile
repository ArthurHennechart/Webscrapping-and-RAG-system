TARGET = rag_system
TEST_TARGET = test

CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude -g
LDFLAGS = -lm

SRC_DIR = src
OBJ_DIR = build
BIN_DIR = bin
INC_DIR = include

SRC = $(filter-out $(SRC_DIR)/test.c, $(wildcard $(SRC_DIR)/*.c))
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

TEST_SRC = $(SRC_DIR)/test.c
TEST_OBJ = $(OBJ_DIR)/test.o

HEADERS = $(wildcard $(INC_DIR)/*.h)

OBJ_NO_MAIN = $(filter-out $(OBJ_DIR)/main.o, $(OBJ))

all: $(BIN_DIR)/$(TARGET)

$(BIN_DIR)/$(TARGET): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)
	@echo " Compilation réussie : $(BIN_DIR)/$(TARGET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/$(TEST_TARGET): $(TEST_OBJ) $(OBJ_NO_MAIN)
	@mkdir -p $(BIN_DIR)
	$(CC) $(TEST_OBJ) $(OBJ_NO_MAIN) -o $@ $(LDFLAGS)
	@echo " Binaire de test compilé"

$(OBJ_DIR)/test.o: $(TEST_SRC) $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(BIN_DIR)/$(TEST_TARGET)
	@if [ -z "$(OPT)" ]; then \
		echo " Utilisation : make test OPT=nom_du_test"; \
	else \
		echo " Lancement du test : $(OPT)"; \
		./$(BIN_DIR)/$(TEST_TARGET) $(OPT); \
	fi

clean:
	rm -rf $(OBJ_DIR)
	@echo " Fichiers objets supprimés"

fclean: clean
	rm -rf $(BIN_DIR)
	@echo " Nettoyage complet"

re: fclean all

run: all
	./$(BIN_DIR)/$(TARGET)

.PHONY: all clean fclean re run test
