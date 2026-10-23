#include <iostream>
#include <vector>
#include <string>

using namespace std;

string caesar_encode(string message, int key) {
    for(char &c : message) 
        c += key;
    return message;
}
string caesar_decode(string message, int key) {
    for(char &c : message) 
        c -= key;
    return message;
}

string encode(string message, int key) {
    key = ((key%26)+26)%26;

    for(char &c : message) {
        if (c>'a' && c<'z'){
            c = 'a' + ((c-'a')+key)%26;
        }else if (c>'A' && c<'Z') {
            c = 'A' + ((c-'A')+key)%26;
        }
    }
    return message;
}
string decode(string message, int key) {
    return encode(message, -key);
}

int main() {
    string m = "Caesar's cipher test";

    cout << (m = caesar_encode(m, 3)) << endl;
    cout << caesar_decode(m, 3) << endl;

    string a = "Caesar's cipher test";

    cout << (a = encode(a, 3)) << endl;
    cout << decode(a, 3) << endl;
}