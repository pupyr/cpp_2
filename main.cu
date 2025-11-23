#include <iostream>
#include <cuda_runtime.h>
#include "cpp_2/Timer.h"

using namespace std;

__global__ void vectorAdd(const float *A, const float *B, float *C, int numElements)
{
    int i = blockDim.x * blockIdx.x + threadIdx.x;
    if (i < numElements) {
        C[i] = A[i] - B[i];
    }
}
#ifndef WIDTH
#define WIDTH 2048
#endif

#ifndef HEIGHT
#define HEIGHT 2048
#endif


int main(){
	int threadsPerBlock = 256;
	int dimention = HEIGHT*WIDTH;
    	int blocksPerGrid   = (dimention + threadsPerBlock - 1) / threadsPerBlock;

	float *A = (float*) malloc (sizeof(float)*dimention),
	      *B = (float*) malloc (sizeof(float)*dimention),
	      *C = (float*) malloc (sizeof(float)*dimention);
	for(int i=0; i<WIDTH; i++)
		for(int j=0; j<HEIGHT; j++){
			A[i*WIDTH+j]=2;
			B[i*WIDTH+j]=1;
		}

	size_t size        = dimention * sizeof(float);
	float *d_A = NULL;
	cudaMalloc((void **)&d_A, size);

	float *d_B = NULL;
	cudaMalloc((void **)&d_B, size);

	float *d_C = NULL;
	cudaMalloc((void **)&d_C, size);

	cudaMemcpy(d_A, A, size, cudaMemcpyHostToDevice);
	cudaMemcpy(d_B, B, size, cudaMemcpyHostToDevice);

	Timer t;
	t.start();
	vectorAdd<<<blocksPerGrid, threadsPerBlock>>>(d_A, d_B, d_C, dimention);
	t.stop();

	cudaMemcpy(C, d_C, size, cudaMemcpyDeviceToHost);

	int result = 0;
	for(int i=0; i<WIDTH;i++)
		for(int j=0; j<HEIGHT; j++)
			result+=C[i*WIDTH+j];

	cout<<"cuda     : "<<result<<" : "<<t.elapsed()<<endl;

	free(A);
	free(B);
	free(C);
	cudaFree(d_A);
	cudaFree(d_B);
	cudaFree(d_C);

}
