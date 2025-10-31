
#define MODULE
#define __KERNEL__
#include<linux/kernel.h>
#include<linux/module.h>
#include<linux/fs.h>
#include<linux/ioport.h>
#include<linux/delay.h>
#include<asm/uaccess.h>
#include<asm/io.h>

int my_open(struct inode*,struct file*);
int my_close(struct inode*,struct file*);
ssize_t my_write(struct file*,const char*,size_t,loff_t*);
MODULE_LICENSE("GPL");
struct file_operations fops={
				open: my_open,
				release:my_close,
				write: my_write				
				};

int major;
int init_module()
{

if((major=register_chrdev(0,"p_driver",&fops))<0)
{
printk("\nin init module\n");
}
printk("major number is =%d",major);
if(check_region(0x378,3)<0)
printk("ERROR WHILE ALLOCATING REGION");
request_region(0x378,3,"my_parallel");
return 0;
}

void cleanup_module()
{
release_region(0x378,3);
unregister_chrdev(major,"p_driver");
printk("\nin cleanup module byyyyyyyyyyyyy\n");
}

int my_open(struct inode *inode1,struct file *file1)
{
MOD_INC_USE_COUNT;
printk("IN OPEN MODULE\n");
return 0;
}

int my_close(struct inode *inode,struct file *file1)
{
MOD_DEC_USE_COUNT;
return 0;
}
ssize_t my_write(struct file *file1,const char *buff,size_t count,loff_t *offp)
{
int i;
printk("INwrite module\n");
get_user(i,buff);
outb(i,0x378);
printk("\n%d",i);
mdelay(10);
return count;
}
