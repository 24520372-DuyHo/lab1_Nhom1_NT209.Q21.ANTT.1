// ConsoleApplication2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <stdio.h>
//1.1
int negative(int x)
{
	return ~x + 1; //Dung phep NOT bitwise va cong 1 de tinh -x = ~x + 1
}

//1.2
int cal50x(int x) {
	return (x << 5) + (x << 4) + (x << 1); //Dung phep dich trai de tinh 50*x = 32*x + 16*x + 2*x
}

//1.3
int getByte(int x, int n)
{
    int c = n << 3;
    int b = 0xFF << c;
    x = x & b;
    x = x >> c;
    return x;
}

//1.4
int flipByte(int x, int n) {

    int c = n << 3;
    int b = 0xFF << c;
    int a = x & b;
    a = a >> c;
    a = ~a;
    a = a & 0xff;
    a = a << c;
    b = ~b;
    x = x & b;
    x = x + a;
    return x;
}

//1.5
unsigned int divpw2(unsigned int x, int n) {
	int i = (n >> 31); //Kiem tra n am hay duong. Duong i = 0 , am i = 1
	int left = (~n + 1) & i; //Neu n am thi left = -n, neu n duong thi left = 0
	int right = n & ~i; //Neu n duong thi right = n, neu n am thi right = 0
	unsigned int left_r = x << left; //neu n am thi kq x/2^n <=> x*2^(-n) <=> x << -n <= x << left, neu n duong thi kq x/2^n <=> x >> n <=> x >> right
	unsigned int right_r = x >> right; //neu n duong thi kq x/2^n <=> x >> n <=> x >> right
	return (left_r & i) | (right_r & ~i); //neu i = 0 thi se gan left_r = 0 va tra ve right_r, neu i = 1 => ~i = 0 va se gan right_r = 0 va tra ve left_r
}
//2.1
int isOpposite(int x, int y) {
	return !(x + y) & !!x; //Neu x + y = 0 va x khac 0 thi tra ve 1, nguoc lai tra ve 0
}

//2.2
int is16x(int x) {
    int result = x >> 4;//Chia x cho 16
	return !((result << 4) + (~x + 1));//lay ket qua chia nhan lai voi 16 roi cong voi -x 
	//Neu ket qua = 0 thi x chia het cho 16 va tra ve 1, nguoc lai tra ve 0
}

//2.3
int isPositive(int x) {
    return !(x>>31) & !!x;//Kiem tra x am hay khong am va x co khac 0 hay khong. 
}

//2.4
int isGE2n(int x, int n) {
    return x;
}

int main()
{
    int score = 0;
    // 1.1
    printf("1.1 negative");
    if (negative(0) == 0 && negative(9) == -9 && negative(-5) == 5)
    {
        printf("\tPass.");
        score += 1;
    }
    else
        printf("\tFailed.");

    //1.2
    printf("\n1.2 cal50x");
    if (cal50x(0) == 0 && cal50x(10) == 500 && cal50x(-5) == -250)
    {
        printf("\tPass.");
        score += 1;
    }
    else
        printf("\tFailed.");

    //1.3
    printf("\n1.3 getByte");
    if (getByte(26, 0) == 0x1A && getByte(0x11223344, 1) == 0x33)
    {
        printf("\tPass.");
        score += 2;
    }
    else
        printf("\tFailed.");

    //1.4
    printf("\n1.4 flipByte");
    if (flipByte(10, 0) == 245 && flipByte(0, 1) == 65280 && flipByte(0x5501, 1) == 0xaa01)
    {
        printf("\tPass.");
        score += 2;
    }
    else
        printf("\tFailed.");
    int c = divpw2(15, -2);
	printf("\n%d", c);
    //1.5
    printf("\n1.5 divpw2");
    if (divpw2(0xfffffff, -4) == 0xfffffff0 && divpw2(15, -2) == 60 && divpw2(2, -4) == 32)
    {
        if (divpw2(10, 1) == 5 && divpw2(50, 2) == 12)
        {
            printf("\tAdvanced Pass.");
            score += 4;
        }
        else
        {
            printf("\tPass.");
            score += 3;
        }
    }
    else
        printf("\tFailed.");

    //2.1
    printf("\n2.1 isOpposite");
    if (isOpposite(4, 4) == 0 && isOpposite(-2, 2) == 1 && isOpposite(5, -6) == 0 && isOpposite(0, 0) == 0)
    {
        printf("\tPass.");
        score += 2;
    }
    else
        printf("\tFailed.");

    //2.2
    printf("\n2.2 is16x");
    if (is16x(16) == 1 && is16x(23) == 0 && is16x(0) == 1)
    {
        printf("\tPass.");
        score += 2;
    }
    else
        printf("\tFailed.");

    //2.3
    printf("\n2.3 isPositive");
    if (isPositive(16) == 1 && isPositive(0) == 0 && isPositive(-8) == 0)
    {
        printf("\tPass.");
        score += 3;
    }
    else
        printf("\tFailed.");

    //2.4
    printf("\n2.4 isGE2n");
    if (isGE2n(15, 1) == 1 && isGE2n(8, 3) == 1 && isGE2n(12, 4) == 0)
    {
        printf("\tPass.");
        score += 3;
    }
    else
        printf("\tFailed.");

    printf("\n------\nYour score: %.1f", (float)score / 2);
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
