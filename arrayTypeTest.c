/*=====================================================================================
배열에서 array notation과 pointer notation을 다루다가 한가지 의문이 생겼다.
int arr[2][5]로 선언한 배열이 있다고 가정하자
이전에 배웠던 내용에 따르면 arr을 함수에 인자로 보내면 int (*)[5] type으로 보냈다. 
따라서 나는 arr만 적으면 int (*)[5]이 되는구나라고 생각했다.

그런데  int arr[2][5]를 선언한 main함수에서 sizeof(arr)을 하면 40이 나왔다. 내 생각에는 arr은 int (*)[5] type인데(즉, 포인터인데)
왜 8이 아니라 40일까 싶어서 개념에 혼돈이 있는 걸 느끼고 배열의 타입에 대해 제대로 정리해보기로 했다.
=======================================================================================
*/

/*
의문 : 만약 arr이 int (*)[5]를 똑같이 가리킨다면 둘다 8이 나와야 한다고 생각하는데 왜 main함수 내에서는  
<출력>
inside of main function : 40
outside of main function : 8
*/
#include<stdio.h>

// void test(int (*arr)[5]){
//     printf("outside of main function : %d", sizeof(arr));
// }

// int main(){
//     int arr[2][5];
//     printf("inside of main function : %d\n", sizeof(arr));
//     test(arr);

// }


/*
위에서의 출력 결과로 나는 선언한 함수 안에서는 그냥 배열 자체로 존재하고, 함수로 인자로 넘기게 된다면 그때 pointer로 변환되는구나 라고 생각을 했다. 
따라서 _Generic을 활용해서 선언한 stack frame 내부에서 어떤 type으로 arr이 존재하는지를 알아보았다.

<출력>
결과: Pointer to 1D Array
*/

// int main() {
//     int arr[2][5];

//     // _Generic은 타입에 따라 다른 문자열을 반환하는 매크로입니다.
//     char* typeName = _Generic(arr,
//         int [2][5]: "2D Array",
//         int (*)[5]: "Pointer to 1D Array",
//         int *:         "Pointer to int",
//         default:       "Unknown"
//     );

//     printf("결과: %s\n", typeName);
//     return 0;
// }

/*
머리가 복잡해졌다.
도대체 int arr[2][5]에서 arr은 type이 무엇인것인가. 혼란이 찾아왔다.
공식문서를 조사해본 결과 이유를 알수있었다.

cppreference 에 
Array to pointer conversion에 이런내용이 있었다.


Array to pointer conversion
Any lvalue expression of array type, when used in any context other than

as the operand of the address-of operator
as the operand of sizeof
as the operand of typeof and typeof_unqual (since C23)
as the string literal used for array initialization
as the operand of _Alignof(since C11)(until C23)alignof(since C23)
(since C11)
undergoes an implicit conversion to the pointer to its first element.

위에 경우들을 제외하고 모든 lvalue 표현식의 배열은 pointer to its first element 로 decay를 겪는다는 것이다.
cf) lvalue expression은 대입문에 왼쪽에 적을수있는 즉, 실제 할당받은 메모리 주소가 있는 값을 나타냅니다.
cf) decay란 퇴화라는 의미로 현재가지고 있는 정보를 잃는 것을 말한다. 여기서는 배열의 크기정보를 잃었으니 decay라고 부른다.

또한 cppreference의 Array declaration의 첫번째 내용을 보면
Array is a type consisting of a contiguously allocated nonempty sequence of objects with a particular element type. 
이런 내용이 있다

즉 array는 하나의 타입으로, 일련의 동일한 타입의 객체들이 메모리 상에 '연속적으로 할당된(Contiguously allocated)' 
비어있지 않은 묶음(Sequence)이다.

이를 보면 알수있드시 array 선언시에는 pointer가 아닌 array type이다, 그러나 대부분의 경우 사용시 pointer to its first element로 decay되는 것이다.


그럼 첫실험으로 다시 가보자
거기서는 sizeof(arr)이 main에서느 40이 나왔다, 그 이유는 sizeof가 공식문서에 보면 decay를 겪지않는 경우에 들어있다.
그러나 함수로 보낸 후에는 8이 나온다, 이건 이미 sizeof전에 함수로 보내는 행동에서 pointer로 변환되었기 때문에 그런것이었다.

즉 정리하면, 배열은 선언 시 array type으로 선언, 하지만 몇몇 경우를 제외하고는 사용시 pointer로 변환된다.

이렇게 변환되는 이유는 배열은 메모리 크기가 크기 때문에 사용시 잘못하면 데이터가 통째로 복사될수 있다. 따라서 pointer를 통해 불필요한
메모리 복사를 막기 위해서가 가장 큰 이유이다.(함수는 기본적으로 copy by value니까)
*/

/*
추가실험
위에 공식문서를 보면 &는 decay가 안된다고 나와있다.
이것이 이차원 배열 arr에서, &arr의 type이 int (*)[2][5]인 이유이다. 
&는 decay가 안되기 때문에 배열의 모든 정보를 담고있어야 해서 전체 배열의 주소를 가리키게 된다.
<출력>
결과: pointer to 2D Array

*/

int main() {
    int arr[2][5];

    // _Generic은 타입에 따라 다른 문자열을 반환하는 매크로입니다.
    char* typeName = _Generic(&arr,
        int (*)[2][5]: "pointer to 2D Array",
        int (*)[5]: "Pointer to 1D Array",
        int *:         "Pointer to int",
        default:       "Unknown"
    );

    printf("결과: %s\n", typeName);
    return 0;
}