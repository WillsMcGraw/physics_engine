CC = gcc
CFLAGS = -Wall -Wextra
LDFLAGS = -lraylib -lm

TARGET = simulator

SRCS = main.c vector.c basic_vector.c uniform_grid.c record.c min_max.c vector_frame_pair.c 
OBJS = $(SRCS:.c=.o)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)