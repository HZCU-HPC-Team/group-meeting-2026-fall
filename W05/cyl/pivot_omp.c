#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/time.h>
#include <omp.h> // 🔥 引入 OpenMP 头文件

// ==========================================
// 计算距离函数
// ==========================================
double SumDistance(const int k, const int n, const int dim, double* coord, int* pivots){
    double* rebuiltCoord = (double*)malloc(sizeof(double) * n * k);
    for(int i=0; i<n*k; i++){
        rebuiltCoord[i] = 0;
    }

    // Rebuild coordinates
    for(int i=0; i<n; i++){
        for(int ki=0; ki<k; ki++){
            double distance = 0;
            int pivoti = pivots[ki];
            for(int j=0; j<dim; j++){
                distance += pow(coord[pivoti*dim + j] - coord[i*dim + j], 2);
            }
            rebuiltCoord[i*k + ki] = sqrt(distance);
        }
    }

    // Calculate the sum of Chebyshev distance
    double chebyshevSum = 0;
    // 🔥 优化：OpenMP reduction 并行累加
    #pragma omp parallel for reduction(+:chebyshevSum)
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            double chebyshev = 0;
            for(int ki=0; ki<k; ki++){
                double dis = fabs(rebuiltCoord[i*k + ki] - rebuiltCoord[j*k + ki]);
                chebyshev = dis > chebyshev ? dis : chebyshev;
            }
            chebyshevSum += chebyshev;
        }
    }

    free(rebuiltCoord);
    return chebyshevSum;
}

// ==========================================
// 递归组合函数
// ==========================================
void Combination(int ki, const int k, const int n, const int dim, const int M, double* coord, int* pivots,
                 double* maxDistanceSum, int* maxDisSumPivots, double* minDistanceSum, int* minDisSumPivots){
    
    if(ki == k - 1){
        for(int i = pivots[ki-1] + 1; i < n; i++){
            pivots[ki] = i;
            double distanceSum = SumDistance(k, n, dim, coord, pivots);

            // 🔥 关键优化：多线程写入全局榜单时加锁
            #pragma omp critical
            {
                maxDistanceSum[M] = distanceSum;
                minDistanceSum[M] = distanceSum;
                for(int kj=0; kj<k; kj++){
                    maxDisSumPivots[M*k + kj] = pivots[kj];
                    minDisSumPivots[M*k + kj] = pivots[kj];
                }
                
                // 插入排序 max
                for(int a=M; a>0; a--){
                    if(maxDistanceSum[a] > maxDistanceSum[a-1]){
                        double temp = maxDistanceSum[a];
                        maxDistanceSum[a] = maxDistanceSum[a-1];
                        maxDistanceSum[a-1] = temp;
                        for(int kj=0; kj<k; kj++){
                            int t = maxDisSumPivots[a*k + kj];
                            maxDisSumPivots[a*k + kj] = maxDisSumPivots[(a-1)*k + kj];
                            maxDisSumPivots[(a-1)*k + kj] = t;
                        }
                    }
                }
                // 插入排序 min
                for(int a=M; a>0; a--){
                    if(minDistanceSum[a] < minDistanceSum[a-1]){
                        double temp = minDistanceSum[a];
                        minDistanceSum[a] = minDistanceSum[a-1];
                        minDistanceSum[a-1] = temp;
                        for(int kj=0; kj<k; kj++){
                            int t = minDisSumPivots[a*k + kj];
                            minDisSumPivots[a*k + kj] = minDisSumPivots[(a-1)*k + kj];
                            minDisSumPivots[(a-1)*k + kj] = t;
                        }
                    }
                }
            }
        }
        return;
    }

    // 🔥 核心优化：在最外层组合循环上加并行
    if(ki == 0) {
        #pragma omp parallel for
        for(int i = pivots[ki-1] + 1; i < n; i++) {
            // 为每个线程创建独立的 pivots 数组，防止线程间互相篡改
            int local_pivots[20]; 
            for(int p = 0; p < k; p++) local_pivots[p] = pivots[p];
            local_pivots[ki] = i;
            
            Combination(ki + 1, k, n, dim, M, coord, local_pivots, maxDistanceSum, maxDisSumPivots, minDistanceSum, minDisSumPivots);
        }
    } else {
        for(int i = pivots[ki-1] + 1; i < n; i++) {
            pivots[ki] = i;
            Combination(ki + 1, k, n, dim, M, coord, pivots, maxDistanceSum, maxDisSumPivots, minDistanceSum, minDisSumPivots);
        }
    }
}

int main(int argc, char* argv[]){
    char* filename = (char*)"uniformvector-2dim-5h.txt";
    if( argc==2 ) filename = argv[1];
    else if(argc != 1) { printf("Usage: ./pivot <filename>\n"); return -1; }
    
    const int M = 1000;
    int dim, n, k;

    FILE* file = fopen(filename, "r");
    if( file == NULL ) { printf("%s file not found.\n", filename); return -1; }
    
    if (fscanf(file, "%d", &dim) != 1) return -1;
    if (fscanf(file, "%d", &n) != 1) return -1;
    if (fscanf(file, "%d", &k) != 1) return -1;
    
    printf("dim = %d, n = %d, k = %d\n", dim, n, k);

    struct timeval start, end;
    gettimeofday(&start, NULL);

    double* coord = (double*)malloc(sizeof(double) * dim * n);
    for(int i=0; i<n; i++){
        for(int j=0; j<dim; j++){
            if (fscanf(file, "%lf", &coord[i*dim + j]) != 1) return -1;
        }
    }
    fclose(file);

    double* maxDistanceSum = (double*)malloc(sizeof(double) * (M+1));
    double* minDistanceSum = (double*)malloc(sizeof(double) * (M+1));
    for(int i=0; i<M; i++) {
        maxDistanceSum[i] = 0;
        minDistanceSum[i] = __DBL_MAX__;
    }
    
    int* maxDisSumPivots = (int*)malloc(sizeof(int) * k * (M+1));
    int* minDisSumPivots = (int*)malloc(sizeof(int) * k * (M+1));
    for(int i=0; i<M; i++) {
        for(int ki=0; ki<k; ki++) {
            maxDisSumPivots[i*k + ki] = 0;
            minDisSumPivots[i*k + ki] = 0;
        }
    }

    int* temp = (int*)malloc(sizeof(int) * (k+1));
    temp[0] = -1;

    Combination(0, k, n, dim, M, coord, &temp[1], maxDistanceSum, maxDisSumPivots, minDistanceSum, minDisSumPivots);

    gettimeofday(&end, NULL);
    printf("Using time : %f ms\n", (end.tv_sec-start.tv_sec)*1000.0+(end.tv_usec-start.tv_usec)/1000.0);

    FILE* out = fopen("result.txt", "w");
    for(int i=0; i<M; i++){
        for(int ki=0; ki<k-1; ki++) fprintf(out, "%d ", maxDisSumPivots[i*k + ki]);
        fprintf(out, "%d\n", maxDisSumPivots[i*k + k-1]);
    }
    for(int i=0; i<M; i++){
        for(int ki=0; ki<k-1; ki++) fprintf(out, "%d ", minDisSumPivots[i*k + ki]);
        fprintf(out, "%d\n", minDisSumPivots[i*k + k-1]);
    }
    fclose(out);

    free(coord); free(maxDistanceSum); free(minDistanceSum);
    free(maxDisSumPivots); free(minDisSumPivots); free(temp);

    return 0;
}