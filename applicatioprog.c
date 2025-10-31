#include<stdio.h>
#include<fcntl.h>
int main()
{
char buff;
long int i=10,j=10000000;
int fd;
fd=open("p_driver",O_RDWR);
printf("%d\n",fd);
while(1)
{
buff=0x01;
write(fd,&buff,sizeof(buff));

buff=0x02;
write(fd,&buff,sizeof(buff));

buff=0x04;
write(fd,&buff,sizeof(buff));

buff=0x08;
write(fd,&buff,sizeof(buff));
}
close(fd);
return 0;
}
