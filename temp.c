// #include <stdio.h>

// int func(int (*arr)[3][2][4]){
//     printf("sizof : %d", sizeof(arr));
// }
// int main() {
//     int arr3d[3][2][4];

//     // _Generic은 타입에 따라 다른 문자열을 반환하는 매크로입니다.
//     char* typeName = _Generic(arr3d[1],
//         int (*)[2][4]: "Pointer to 2D Array (Book is right)",
//         int (*)[4]:    "Pointer to 1D Array (YOU are right)",
//         int *:         "Pointer to int",
//         default:       "Unknown"
//     );

//     printf("결과: %s\n", typeName);
//     func(&arr3d);
//     return 0;
// }
// //#include <stdio.h>

// // int main() {
// //     int arr3d[3][2][4];

// //     // __builtin_types_compatible_p: 두 타입이 똑같은지 비교하는 함수 (GCC 전용)
    
// //     // Q1: arr3d[1]의 원본 타입이 int[2][4] (배열)인가요?
// //     if (__builtin_types_compatible_p(__typeof__(arr3d[1]), int[2][4])) {
// //         printf("정답! 본캐는 int[2][4] (배열) 입니다.\n");
// //     } 
    
// //     // Q2: arr3d[1]의 원본 타입이 int(*)[4] (포인터)인가요?
// //     if (__builtin_types_compatible_p(__typeof__(arr3d[1]), int(*)[4])) {
// //         printf("땡! 포인터 아닙니다.\n");
// //     }

// //         printf("%s", typeof(arr3d));

// //     return 0;
// // }
//#include <stdio.h>

// int main() {
//     int arr[3][2][4];

//     // 1. typeof를 사용해 'temp'라는 변수를 만듭니다.
//     //    만약 typeof가 배열 원본을 유지한다면 temp는 [3][2][4] 배열일 것입니다.
//     typeof(arr) temp; 

//     // 2. [함정 발동]
//     //    말도 안 되는 'float 포인터'에 대입해 봅니다.
//     //    컴파일러는 화를 내며 temp의 진짜 타입을 말할 것입니다.
//     float *trap = temp; 

//     return 0;
// }

#include <stdio.h>

int main() {
    int arr[3][2][4];

    // 확인 사살:
    // 배열에다가 정수를 억지로 넣어봅니다.
    // (Decay가 일어나기 전에 "대입 불가" 에러가 먼저 뜹니다)
    
    arr = 10; 

    return 0;
}