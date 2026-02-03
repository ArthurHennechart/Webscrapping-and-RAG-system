TARGET = rag_system
TEST_TARGET = test
SIMPL_TARGET = simplifier

CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude -g
LDFLAGS = -lm

SRC_DIR = src
OBJ_DIR = build
BIN_DIR = bin
INC_DIR = include

SRC = $(filter-out $(SRC_DIR)/test.c $(SRC_DIR)/simplifier.c, $(wildcard $(SRC_DIR)/*.c))
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

TEST_SRC = $(SRC_DIR)/test.c
TEST_OBJ = $(OBJ_DIR)/test.o

SIMPL_SRC = $(SRC_DIR)/simplifier.c
SIMPL_OBJ = $(OBJ_DIR)/simplifier.o

HEADERS = $(wildcard $(INC_DIR)/*.h)

OBJ_NO_MAIN_SIMPL = $(filter-out $(OBJ_DIR)/main.o $(OBJ_DIR)/simplifier.o, $(OBJ))
OBJ_NO_MAIN_TEST =  $(filter-out $(OBJ_DIR)/main.o $(OBJ_DIR)/test.o, $(OBJ))

all: $(BIN_DIR)/$(TARGET)

$(BIN_DIR)/$(TARGET): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)
	@echo " Compilation réussie : $(BIN_DIR)/$(TARGET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/$(TEST_TARGET): $(TEST_OBJ) $(OBJ_NO_MAIN_SIMPL)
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

$(BIN_DIR)/$(SIMPL_TARGET): $(SIMPL_OBJ) $(OBJ_NO_MAIN_TEST)
	@mkdir -p $(BIN_DIR)
	$(CC) $(SIMPL_OBJ) $(OBJ_NO_MAIN_TEST) -o $@ $(LDFLAGS)
	@echo " Binaire de simplification compilé"

$(OBJ_DIR)/simplifier.o: $(SIMPL_SRC) $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

simplifier: $(BIN_DIR)/$(SIMPL_TARGET)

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
