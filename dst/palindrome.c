#include <stdio.h>
int main() {
	int n;
	scanf("%d", &n);
	int flag=0;
	
	for(int a=0;a<=9;++a){
		if(n==a||n==11*a)
			flag=1;
	}
	for(int a=1;a<=9;++a){
		for(int b=0;b<=9;++b){
			if(n==a*101+b*10 || n==a*1001+b*110)
				flag=1;
		}
	}
	for(int a=1;a<=9;++a){
		for(int b=0;b<=9;++b){
			for(int c=0;c<=9;++c){
				if(n==10001*a+1010*b+100*c){
					flag=1;
				}
			}
		}
	}
	

	if (flag==1) {
		printf("Y\n");
	} else {
		printf("N\n");
	}
	return 0;
}
