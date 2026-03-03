TARGET		  	?= imx6ull_project
OUTPUT_DIR		?= output

CROSS_COMPILE 	?= arm-linux-gnueabihf-
CC 				:= $(CROSS_COMPILE)gcc
LD				:= $(CROSS_COMPILE)ld
AR				:= $(CROSS_COMPILE)ar
OBJCOPY 		:= $(CROSS_COMPILE)objcopy
OBJDUMP 		:= $(CROSS_COMPILE)objdump

# mkimage工具路径
MKIMAGE_TOOL = ../tool/mkimage
# imximage配置文件路径
MKIMAGE_CFG = ../tool/imximage.cfg.cfgtmp
# 程序入口地址（-e参数的值）
ENTRY_ADDR = 0x87800000

# 编译参数: 1、开启 GCC 内置的绝大多数有用警告; 2、不链接标准库(如libc、libm等, 必选); 3、生成调试信息； 4、禁用栈保护机制
CFLAGS = -Wall -nostdlib -g -fno-stack-protector -O2
# 链接参数：栈区域无执行权限
LDFLAGS = -znoexecstack

# 头文件路径变量
INCDIRS 		:= imx6ull \
				   bsp/clk \
				   bsp/delay \
				   bsp/led  \
				   bsp/gpio \
				   bsp/key \
				   common

# 源文件路径变量
SRCDIRS			:= project \
				   bsp/clk \
				   bsp/delay \
				   bsp/led  \
				   bsp/key \
				   bsp/gpio

# 头文件 & 源文件路径变量
INCLUDE			:= $(patsubst %, -I %, $(INCDIRS))
SFILES			:= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.S))
CFILES			:= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))
SFILENDIR		:= $(notdir  $(SFILES))
CFILENDIR		:= $(notdir  $(CFILES))

# 生成对象变量用于将.o文件生成到指定目录
SOBJS			:= $(patsubst %, $(OUTPUT_DIR)/%, $(SFILENDIR:.S=.o))
COBJS			:= $(patsubst %, $(OUTPUT_DIR)/%, $(CFILENDIR:.c=.o))
OBJS			:= $(SOBJS) $(COBJS)

VPATH			:= $(SRCDIRS)

all: $(TARGET).imx

$(TARGET).imx : $(OBJS)
	$(LD) -T imx6ull.lds -g $(LDFLAGS) -o $(OUTPUT_DIR)/$(TARGET).elf $^
	$(OBJCOPY) -O binary -S $(OUTPUT_DIR)/$(TARGET).elf $(OUTPUT_DIR)/$(TARGET).bin
	$(OBJDUMP) -D -m arm $(OUTPUT_DIR)/$(TARGET).elf > $(OUTPUT_DIR)/$(TARGET).dis
	$(MKIMAGE_TOOL) -n $(MKIMAGE_CFG) -T imximage -e $(ENTRY_ADDR) -d $(OUTPUT_DIR)/$(TARGET).bin $@

$(SOBJS) : $(OUTPUT_DIR)/%.o : %.S
	$(CC) $(CFLAGS) -c $(INCLUDE) -o $@ $<

$(COBJS) : $(OUTPUT_DIR)/%.o : %.c
	$(CC) $(CFLAGS) -c $(INCLUDE) -o $@ $<

clean:
	rm -rf $(TARGET).imx $(OUTPUT_DIR)/*