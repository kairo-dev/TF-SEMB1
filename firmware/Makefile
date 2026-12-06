PROGNAME = blinky

CC = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
CP = arm-none-eabi-objcopy
RM = rm -rf

OBJDIR = build
DEPDIR = deps

CFLAGS = -g -mcpu=cortex-m4 -mthumb -O0 -Wall -Ibsp/inc -Ihal/inc -Istm32/inc
DEPFLAGS = -MMD -MF $(DEPDIR)/$*.d
LFLAGS = -nostdlib -Tstm32f411-flash.ld

SRCS =  $(wildcard *.c)
SRCS += $(wildcard app/src/*.c)
SRCS += $(wildcard bsp/src/*.c)
SRCS += $(wildcard hal/src/*.c)
SRCS += $(wildcard stm32/src/*.c)

OBJS = $(patsubst %.c,$(OBJDIR)/%.o,$(SRCS))
$(shell mkdir -p $(sort $(dir $(OBJS))))

DEPS = $(patsubst %.c,$(DEPDIR)/%.d,$(SRCS))
$(shell mkdir -p $(sort $(dir $(DEPS))))

all: $(PROGNAME).elf

$(PROGNAME).elf: $(OBJS)
	$(LD) $(LFLAGS) $^ -o $@
	$(CP) -O binary $@ $(PROGNAME).bin

$(OBJDIR)/%.o: %.c $(DEPS)
	$(CC) -c $(CFLAGS) $(DEPFLAGS) $< -o $@

$(DEPS):

-include $(DEPS)

clean:
	$(RM) $(OBJDIR) $(DEPDIR) $(PROGNAME).elf $(PROGNAME).bin