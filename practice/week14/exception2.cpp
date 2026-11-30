#include <iostream>
using namespace std;

int main() {
    int pizza_slice = 0;
    int persons = -1;
    int slice_per_person = 0;

    try {
        cout << "피자 조각 수를 입력하시오: ";
        cin >> pizza_slice;

        if (pizza_slice == 0) {
            throw invalid_argument("0은 나눌 수 없습니다.");
        }

        cout << "사람 수를 입력하시오: ";
        cin >> persons;

        if (persons == 0) {
            throw persons;
        }
        slice_per_person = pizza_slice / persons;
        cout << "한 사람당 피자는 " << slice_per_person << "개 입니다." << endl;
    } catch (exception& e) {
        cerr << "에러:  " << e.what() << endl;
    } catch (...) {
        cerr << "에러" << endl;
    }

    return 0;
}