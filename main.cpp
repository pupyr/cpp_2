#include <iostream>
#include <cinttypes>
#include <x86intrin.h>
#include "Timer.h"

#ifndef WIDTH
#define WIDTH 2048
#endif

#ifndef HEIGHT
#define HEIGHT 2048
#endif

int SAD_baseline(int32_t *matrix1, int32_t *matrix2){
    int sum = 0;
    for(int i=0; i<WIDTH;i++)
        for(int j=0; j<HEIGHT;j++)
            sum += matrix1[i*WIDTH+j]-matrix2[i*WIDTH+j];
    return sum;
}

int SAD_SIMD(int32_t* matrix1, int32_t* matrix2){

    auto sum = _mm_setzero_si128();

    for(int i=0; i<WIDTH;i++)
        for(int j=0; j<HEIGHT/4;j++){

            auto sseArr1 = _mm_loadu_si128((__m128i *) &matrix1[i*WIDTH+j*4]);
            auto sseArr2 = _mm_loadu_si128((__m128i *) &matrix2[i*WIDTH+j*4]);
            auto sseSub = _mm_sub_epi32(sseArr1, sseArr2);
            sum = _mm_add_epi32(sseSub, sum);

        }

    int result = 0;
    int32_t tmp[8];
    _mm_storeu_si128((__m128i*)tmp, sum);
    for(int i=0; i<4; i++)
        result += tmp[i];

    return result;
}


int main(){

    Timer t1, t2;

    int32_t *matrix1 = (int32_t*) malloc(sizeof(int32_t)*WIDTH*HEIGHT), 
	    *matrix2 = (int32_t*) malloc(sizeof(int32_t)*WIDTH*HEIGHT);
    for(int i=0; i<WIDTH;i++)
	for(int j=0; j<HEIGHT; j++){
            matrix1[i*WIDTH+j] = 2;
            matrix2[i*WIDTH+j] = 1;
    	}

    t1.start();
    int result1 = SAD_baseline(matrix1,matrix2);
    t1.stop();

    t2.start();
    int result2 = SAD_SIMD(matrix1,matrix2);
    t2.stop();

    std::cout<<"baseline : "<<result1<<" : "<<t1.elapsed()<<std::endl;
    std::cout<<"SIMD     : "<<result2<<" : "<<t2.elapsed()<<std::endl;

}
