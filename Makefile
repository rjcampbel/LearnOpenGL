CC = g++

# Compiler flags to generate .d dependency files
DEPFLAGS = -MT $@ -MMD -MP -MF $(@:.o=.d)

CFLAGS = \
   -arch arm64 \
   -MMD \
   -c \
   -g \
   -O0 \
   -std=c++17 \
   -DGLFW_INCLUDE_GLCOREARB \
   -Wno-deprecated-declarations \
   -Wno-int-to-void-pointer-cast \

INCFLAGS = \
   -I./src \
   -I/opt/homebrew/include \

LDFLAGS = \
   -framework OpenGL \
   -L/opt/homebrew/lib \
   -L"/System/Library/Frameworks/OpenGL.framework/Libraries" \
   -lglfw \
   -lassimp

RM = /bin/rm -rf

SRC_DIR := ./src
BIN_DIR := ./bin
SHADER_DIR := ./res/shaders

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BIN_DIR)/%.o)
DEPS := $(OBJS:%.o=%.d)

all: main

main: $(OBJS)
	@echo "Linking main application"
	@$(CC) $(LDFLAGS) -o bin/main $^

-include $(DEPS)

$(OBJS): bin/%.o: src/%.cpp Makefile | $(BIN_DIR)
	@echo "Compiling $<"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCFLAGS) -c $< -o $@

$(BIN_DIR):
	@mkdir -p $@

clean:
	@echo "Cleaning all targets"
	@$(RM) $(BIN_DIR)/* $(BIN_DIR)
