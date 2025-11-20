#include <bits/stdc++.h>
using namespace std;

string caesarEncrypt(string text, int shift)
{
  string result;
  for (char c : text)
  {
    if (isupper(c))
      result += char((c - 'A' + shift) % 26 + 'A');
    else if (islower(c))
      result += char((c - 'a' + shift) % 26 + 'a');
    else
      result += c;
  }
  return result;
}

string caesarDecrypt(string text, int shift)
{
  string result;
  for (char c : text)
  {
    if (isupper(c))
      result += char((c - 'A' - shift + 26) % 26 + 'A');
    else if (islower(c))
      result += char((c - 'a' - shift + 26) % 26 + 'a');
    else
      result += c;
  }
  return result;
}

int main()
{
  while (true)
  {
    cout << "\n=== CAESAR CIPHER ===\n";
    cout << "1. Encrypt\n";
    cout << "2. Decrypt\n";
    cout << "3. Quit\n";
    cout << "Enter choice: ";

    int choice;
    if (!(cin >> choice))
      return 0;
    cin.ignore();

    if (choice == 3)
      break;

    string text;
    cout << "Enter text: ";
    getline(cin, text);

    int shift;
    cout << "Enter shift value: ";
    cin >> shift;

    if (choice == 1)
    {
      string enc = caesarEncrypt(text, shift);
      cout << "Encrypted: " << enc << "\n";
    }
    else if (choice == 2)
    {
      string dec = caesarDecrypt(text, shift);
      cout << "Decrypted: " << dec << "\n";
    }
    else
    {
      cout << "Invalid choice!\n";
    }
  }
  return 0;
}
