#include<bits/stdc++.h>
using namespace std;

string processKey(string text, string key) {
    string newKey = "";
    int keyIndex = 0;

    for (int i = 0; i < text.length(); i++) {
        if (isalpha(text[i])) {
            newKey += toupper(key[keyIndex % key.length()]);
            keyIndex++;
        } else {
            newKey += text[i];
        }
    }
    return newKey;
}

string encrypt(string plaintext, string key) {
    string ciphertext = "";
    string processedKey = processKey(plaintext, key);

    for (int i = 0; i < plaintext.length(); i++) {
        if (isalpha(plaintext[i])) {
            char base = isupper(plaintext[i]) ? 'A' : 'a';
            int p = plaintext[i] - base;
            int k = processedKey[i] - 'A';
            int c = (p + k) % 26;
            ciphertext += char(base + c);
        } else {
            ciphertext += plaintext[i];
        }
    }
    return ciphertext;
}

string decrypt(string ciphertext, string key) {
    string plaintext = "";
    string processedKey = processKey(ciphertext, key);

    for (int i = 0; i < ciphertext.length(); i++) {
        if (isalpha(ciphertext[i])) {
            char base = isupper(ciphertext[i]) ? 'A' : 'a';
            int c = ciphertext[i] - base;
            int k = processedKey[i] - 'A';
            int p = (c - k + 26) % 26;
            plaintext += char(base + p);
        } else {
            plaintext += ciphertext[i];
        }
    }
    return plaintext;
}

void printEncryptionTable(string plaintext, string key, string ciphertext) {
    cout << "\n ENCRYPTION TABLE " << endl;
    cout << "Position | Plaintext | Key | Plain(num) | Key(num) | Cipher(num) | Ciphertext" << endl;
  

    string processedKey = processKey(plaintext, key);
    int position = 0;

    for (int i = 0; i < plaintext.length(); i++) {
        if (isalpha(plaintext[i])) {
            char p = toupper(plaintext[i]);
            char k = processedKey[i];
            char c = toupper(ciphertext[i]);

            int pNum = p - 'A';
            int kNum = k - 'A';
            int cNum = c - 'A';

            cout << setw(8) << position++ << " | ";
            cout << setw(9) << p << " | ";
            cout << setw(3) << k << " | ";
            cout << setw(10) << pNum << " | ";
            cout << setw(8) << kNum << " | ";
            cout << setw(11) << cNum << " | ";
            cout << setw(10) << c << endl;
        }
    }
}

void printDecryptionTable(string ciphertext, string key, string plaintext) {
    cout << "\n DECRYPTION TABLE " << endl;
    cout << "Position | Ciphertext | Key | Cipher(num) | Key(num) | Plain(num) | Plaintext" << endl;
  
    string processedKey = processKey(ciphertext, key);
    int position = 0;

    for (int i = 0; i < ciphertext.length(); i++) {
        if (isalpha(ciphertext[i])) {
            char c = toupper(ciphertext[i]);
            char k = processedKey[i];
            char p = toupper(plaintext[i]);

            int cNum = c - 'A';
            int kNum = k - 'A';
            int pNum = p - 'A';

            cout << setw(8) << position++ << " | ";
            cout << setw(10) << c << " | ";
            cout << setw(3) << k << " | ";
            cout << setw(11) << cNum << " | ";
            cout << setw(8) << kNum << " | ";
            cout << setw(10) << pNum << " | ";
            cout << setw(9) << p << endl;
        }
    }
}

void printVigenereSquare() {
    cout << "\n VIGENERE SQUARE " << endl;
    cout << "    ";
    for (char c = 'A'; c <= 'Z'; c++) {
        cout << c << " ";
    }
    cout << endl;
    cout << "    ";
    for (int i = 0; i < 26; i++) {
        cout << "--";
    }
    cout << endl;

    for (int i = 0; i < 26; i++) {
        cout << (char)('A' + i) << " | ";
        for (int j = 0; j < 26; j++) {
            cout << (char)('A' + (i + j) % 26) << " ";
        }
        cout << endl;
    }
}

int main() {
    string plaintext, key;

    cout << "VIGENERE CIPHER" << endl;


    cout << "\nEnter plaintext: ";
    getline(cin, plaintext);

    cout << "Enter key: ";
    getline(cin, key);

   
    string cleanKey = "";
    for (char c : key) {
        if (isalpha(c)) {
            cleanKey += toupper(c);
        }
    }
    key = cleanKey;

    if (key.empty()) {
        cout << "Error: Key cannot be empty!" << endl;
        return 1;
    }


    string encrypted = encrypt(plaintext, key);
    cout << "\n-ENCRYPTION" << endl;
    cout << "Plaintext:  " << plaintext << endl;
    cout << "Key:        " << key << endl;
    cout << "Ciphertext: " << encrypted << endl;

    printEncryptionTable(plaintext, key, encrypted);

   
    string decrypted = decrypt(encrypted, key);
    cout << "\nDECRYPTION " << endl;
    cout << "Ciphertext: " << encrypted << endl;
    cout << "Key:        " << key << endl;
    cout << "Plaintext:  " << decrypted << endl;

    printDecryptionTable(encrypted, key, decrypted);

    

    
    char choice;
    cout << "\nDo you want to see the full Vigenere Square? (y/n): ";
    cin >> choice;
    if (tolower(choice) == 'y') {
        printVigenereSquare();
    }

    return 0; // C[i] = (P[i] + K[i]) mod 26
}
