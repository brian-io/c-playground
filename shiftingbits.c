#include <stdio.h>
#include <stdint.h>

uint32_t func(){
    uint32_t c;
	uint32_t i =1;
	while(i != 0){
	if ((c&i) == 0){
		break;
	}
	    i <<= 1;
    };
    
    if (i!=0){
	    c |= i;
	}else{
		c = ~c;
	}

	i >>= 1;
	while(i != 0){
		c &= ~i;
	    i >>= 1;
	};
    printf("Hello I'm c %u", c);
	return c;

}
int main() {
    uint32_t number = 00001010; // Example: binary 0000 1111

    func(number);

    return 0;
}