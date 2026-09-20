# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/08/29 17:28:14 by joolibar          #+#    #+#              #
#    Updated: 2026/09/09 21:14:55 by joolibar         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

################################################################################
#                                   CONFIG                                     #
################################################################################

# Output library name
NAME        = libftprintf.a

# Directory structure
INC_DIR     = inc
SRC_DIR     = src
OBJ_DIR     = obj

################################################################################
#                                   SOURCES                                    #
################################################################################

# Core Dispatcher & Parsing Engine
SRC_CORE    = ft_printf ft_check_specifier

# Character & String Specifiers (%c, %s)
SRC_TEXT    = ft_c ft_s

# Numeric Specifiers (%d, %i, %u)
SRC_NUM     = ft_d ft_i ft_u

# Hexadecimal & Pointer Specifiers (%x, %X, %p)
SRC_HEX     = ft_x ft_x_upper ft_p

# Combined Source List
SRC_FILES   = $(SRC_CORE) $(SRC_TEXT) $(SRC_NUM) $(SRC_HEX)

# Path Resolution
SRCS        = $(addprefix $(SRC_DIR)/, $(addsuffix .c, $(SRC_FILES)))
OBJS        = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

################################################################################
#                                 COMPILATION                                  #
################################################################################

# Compiler and strict 42 flags
CC          = gcc
CFLAGS      = -Wall -Wextra -Werror
INCLUDES    = -I$(INC_DIR)

# File and directory operations
RM          = rm -rf
MKD         = mkdir -p
AR          = ar -rcs

################################################################################
#                              VISUALS & ASSETS                                #
################################################################################

include config/colors.mk
include config/banners.mk

################################################################################
#                                MAKEFILE RULES                                #
################################################################################

# Compile .c -> .o
$(OBJ_DIR)/%.o : $(SRC_DIR)/%.c Makefile
	@$(MKD) $(dir $@)
	@printf "\r\033[K$(C_BLUE)  ›  Compiling: $(C_WHITE)$<...$(C_RESET)"
	@$(CC) $(CFLAGS) -MMD -MP $(INCLUDES) -c $< -o $@

# Build Library
all : banner $(NAME)

# Display Banner
banner:
	@echo "$$BANNER"

# Static Archive
$(NAME) : $(OBJS)
	@$(AR) $(NAME) $(OBJS)
	@echo "\n$(C_GREEN)  ✓  Libftprintf built successfully! $(C_GRAY)[$(NAME)]$(C_RESET)"

# Clean Object Files
clean:
	@$(RM) $(OBJ_DIR)
	@echo "$(C_YELLOW)  ○  Object files cleaned$(C_RESET)"

# Full Cleanup
fclean: clean
	@$(RM) $(NAME)
	@echo "$(C_RED)  ✗  Libraries removed$(C_RESET)"

# Rebuild Everything
re: fclean all
	@echo "\n$(C_ORANGE)  ↺  Rebuild complete$(C_RESET)"

################################################################################
#                                TESTING RULES                                 #
################################################################################

# Run Unit Tests
test: all
	@printf "\n$(C_BLUE)  ›  Compiling ft_printf Tests...$(C_RESET)\n"
	@$(CC) $(CFLAGS) $(INCLUDES) tests/test_printf.c -L. -lftprintf -o run_tests
	@./run_tests
	@$(RM) run_tests

################################################################################
#                                PHONY TARGETS                                 #
################################################################################

.PHONY: all clean fclean re test banner

################################################################################
#                            DEPENDENCY INCLUSION                              #
################################################################################

-include $(OBJS:.o=.d)