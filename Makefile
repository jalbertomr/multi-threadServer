CC=gcc
CFLAGS=-g
SRCDIR=src
BINDIR=bin
OBJDIR=obj
SRCS=$(wildcard $(SRCDIR)/*.c)
OBJS=$(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o, $(SRCS))
OBJS2=$(SRCS:.c=.o)

UTILS_OBJ=$(OBJDIR)/utils.o

all: singleThreadServer multiThreadServer client

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(SRCDIR)/%.h | existsdirs
	$(CC) $(CFLAGS) -c $< -o $@

client: $(SRCDIR)/client.c $(UTILS_OBJ)
	$(CC) $(CFLAGS) -o $(BINDIR)/$@ $^

singleThreadServer: $(SRCDIR)/singleThreadServer.c $(UTILS_OBJ)
	$(CC) $(CFLAGS) -o $(BINDIR)/$@ $^

multiThreadServer: $(SRCDIR)/multiThreadServer.c $(UTILS_OBJ)
	$(CC) $(CFLAGS) -o $(BINDIR)/$@ $^

clean:
	@rm -rf *.dSYM $(OBJDIR)/*.o $(BINDIR)/* 
	@echo cleaned.

check:
	@echo $(SRCS)
	@echo $(OBJS)
	@echo $(OBJS2)

existsdirs:
	@mkdir -p $(OBJDIR)
	@mkdir -p $(BINDIR)