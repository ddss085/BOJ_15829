#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
using namespace std;

string addBig(string a, string b) {
    if (a.size() < b.size()) swap(a, b);

    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    string result = "";
    int carry = 0;

    for (int i = 0; i < (int)a.size(); i++) {
        int digitA = a[i] - '0';
        int digitB = (i < (int)b.size()) ? b[i] - '0' : 0;

        int sum = digitA + digitB + carry;
        result += (sum % 10) + '0';
        carry = sum / 10;
    }

    if (carry) result += carry + '0';

    reverse(result.begin(), result.end());
    return result;
}

string multiplyBig(string a, string b) {
    // 0 처리
    if (a == "0" || b == "0") return "0";

    int n = a.size();
    int m = b.size();

    // 결과 최대 길이 = n + m
    int arr[1000] = { 0 };   // 충분히 크게 잡기 (필요하면 더 크게)

    // 뒤에서부터 곱하기
    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            int mul = (a[i] - '0') * (b[j] - '0');

            int p1 = i + j;       // 올림 자리
            int p2 = i + j + 1;   // 현재 자리

            int sum = mul + arr[p2];

            arr[p2] = sum % 10;
            arr[p1] += sum / 10;
        }
    }

    // 배열 -> 문자열 변환
    string result = "";
    bool started = false;

    for (int i = 0; i < n + m; i++) {
        if (arr[i] != 0) started = true;
        if (started) result += char(arr[i] + '0');
    }

    return result == "" ? "0" : result;
}

string powerBig(string base, int exp) {
    string result = "1";
    while (exp > 0) {
        if (exp % 2 == 1) result = multiplyBig(result, base);
        base = multiplyBig(base, base);
        exp /= 2;
    }
    return result;
}
string modBig(string num, int mod) {
    long long result = 0;

    for (char c : num) {
        result = (result * 10 + (c - '0')) % mod;
    }

    return to_string(result);
}

string getHash(string s)
{
    int lower_s = 'a'-1;
    int r = 31;
    string output = "0";
    int m = 1234567891;
    for (int i = 0; i < s.length(); i++)
    {
        string term = multiplyBig(to_string(s[i] - lower_s), powerBig(to_string(r), i));
        output = addBig(output, term);
    }
    output = modBig(output, m);

    return output;
}

int main()
{
    int num;
    cin >> num;
    char c;
    string input;
    for (int i = 0; i < num; i++)
    {
        cin >> c;
        input += c;
	}
    string output = getHash(input);
    cout << output;
}