#include<bits/stdc++.h>
using namespace std;




int modInverse(int a, int m) {
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1)
            return x;
    }
    return -1;
}


int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}


bool isValidA(int a) {
    return gcd(a, 26) == 1;
}


void printEncryptionMatrix(int a, int b) {
    cout << "\n ENCRYPTION MATRIX " << endl;
    cout << "Plain -> Cipher" << endl;
    

    for (int i = 0; i < 26; i++) {
        char plainChar = 'A' + i;
        int cipherValue = (a * i + b) % 26;
        char cipherChar = 'A' + cipherValue;
        cout << plainChar << ":" << i << " -> " << cipherChar << ":" << cipherValue << endl;
    }
}


void printDecryptionMatrix(int a, int b) {
    int a_inv = modInverse(a, 26);

    cout << "\n DECRYPTION MATRIX ===" << endl;
    cout << "Cipher -> Plain" << endl;
   
    for (int i = 0; i < 26; i++) {
        char cipherChar = 'A' + i;
        int plainValue = (a_inv * (i - b + 26)) % 26;
        char plainChar = 'A' + plainValue;
        cout << cipherChar << ":" << i << " -> " << plainChar << ":" << plainValue << endl;
    }
}


string encrypt(string plaintext, int a, int b) {
    string ciphertext = "";

    for (char ch : plaintext) {
        if (isalpha(ch)) {
            char base = isupper(ch) ? 'A' : 'a';
            int x = ch - base;
            int encrypted = (a * x + b) % 26;
            ciphertext += char(base + encrypted);
        } else {
            ciphertext += ch; 
        }
    }

    return ciphertext;
}


string decrypt(string ciphertext, int a, int b) {
    string plaintext = "";
    int a_inv = modInverse(a, 26);

    for (char ch : ciphertext) {
        if (isalpha(ch)) {
            char base = isupper(ch) ? 'A' : 'a';
            int y = ch - base;
            int decrypted = (a_inv * (y - b + 26)) % 26;
            plaintext += char(base + decrypted);
        } else {
            plaintext += ch; 
        }
    }

    return plaintext;
}

int main() {
    int a, b;
    string text;

    cout << "AFFINE CIPHER " << endl;


 
    do {
        cout << "\nEnter value for 'a': ";
        cin >> a;

        if (!isValidA(a)) {
            cout << "Error: 'a' must be coprime with 26. Try again." << endl;
        }
    } while (!isValidA(a));

  
    cout << "Enter value for 'b': ";
    cin >> b;
    b = b % 26; 

    cin.ignore();

    
    cout << "\nEnter text to encrypt: ";
    getline(cin, text);

    
    string encrypted = encrypt(text, a, b);
    cout << "\n--- ENCRYPTION ---" << endl;
    cout << "Plaintext:  " << text << endl;
    cout << "Ciphertext: " << encrypted << endl;

 printEncryptionMatrix(a, b);

    string decrypted = decrypt(encrypted, a, b);
    cout << "\n--- DECRYPTION ---" << endl;
    cout << "Ciphertext: " << encrypted << endl;
    cout << "Plaintext:  " << decrypted << endl;

   
    printDecryptionMatrix(a, b);

    cout << "\nVERIFICATION " << endl;
    cout << "Original text matches decrypted text: "
         << (text == decrypted ? "YES" : "NO") << endl;

    return 0;
}
