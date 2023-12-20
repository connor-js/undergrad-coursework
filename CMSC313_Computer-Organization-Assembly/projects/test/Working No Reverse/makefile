FILE  = main
FILE2 = cFunctions

# Default target
all: $(FILE)

# Compiling and linking the main assembly file and C file
$(FILE): $(FILE).asm $(FILE2).c
	nasm -f elf64 -l $(FILE).lst $(FILE).asm -o $(FILE).o
	gcc -c $(FILE2).c -o $(FILE2).o
	gcc -m64 -o $(FILE) $(FILE).o $(FILE2).o -lm

# Running the executable
run: $(FILE)
	./$(FILE)

# Cleaning up object files and listing files
clean: 
	rm -f *.o *.lst
