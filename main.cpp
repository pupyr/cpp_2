#include <iostream>
#include <cinttypes>
#include <x86intrin.h>
#include "Timer.h"

#define WIDTH 128
#define HEIGHT 128

int SAD_baseline(int16_t matrix1[WIDTH][HEIGHT], int16_t matrix2[WIDTH][HEIGHT]){
    int sum = 0;
    for(int i=0; i<WIDTH;i++)
        for(int j=0; j<HEIGHT;j++)
            sum += matrix1[i][j]-matrix2[i][j];
    return sum;
}

int SAD_SIMD(int16_t matrix1[WIDTH][HEIGHT], int16_t matrix2[WIDTH][HEIGHT]){

    auto sum = _mm_setzero_si128();

    for(int i=0; i<WIDTH;i++)
        for(int j=0; j<HEIGHT/8;j++){

            auto sseArr1 = _mm_loadu_si128((__m128i *) &matrix1[i][j*8]);
            auto sseArr2 = _mm_loadu_si128((__m128i *) &matrix2[i][j*8]);
            auto sseSub = _mm_subs_epi16(sseArr1, sseArr2);
            sum = _mm_adds_epi16(sseSub, sum);

        }

    int result = 0;
    int16_t tmp[8];
    _mm_storeu_si128((__m128i*)tmp, sum);
    for(int i=0; i<8; i++)
        result += tmp[i];

    return result;
}


int main(){

    Timer t1, t2;

    int16_t matrix1[WIDTH][HEIGHT], matrix2[WIDTH][HEIGHT];
    for(int i=0; i<WIDTH;i++)
        for(int j=0; j<HEIGHT;j++){
            matrix1[i][j] = 2;
            matrix2[i][j] = 1;
        }

    t1.start();
    int result1 = SAD_baseline(matrix1,matrix2);
    t1.stop();
    
    t2.start();
    int result2 = SAD_SIMD(matrix1,matrix2);
    t2.stop();

    std::cout<<result1<<" : "<<t1.elapsed()<<std::endl;
    std::cout<<result2<<" : "<<t2.elapsed()<<std::endl;

}