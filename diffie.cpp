#include <bits/stdc++.h>
using namespace std;

#define int long long

int binpow(int a, int b, int P)
{
  if (b == 0)
    return 1;
  if (b % 2 == 1)
    return (a * binpow(a, b - 1, P)) % P;
  int temp = binpow(a, b / 2, P);
  return (temp * temp) % P;
}

void diffieHellman(int P, int G, int a, int b)
{
  cout << "The value of P : " << P << endl;
  cout << "The value of G : " << G << endl;

  cout << "The private key a for Alice : " << a << endl;
  int x = binpow(G, a, P);
  cout << "Alice's public key (x) : " << x << endl;

  cout << "The private key b for Bob : " << b << endl;
  int y = binpow(G, b, P);
  cout << "Bob's public key (y) : " << y << endl;

  int ka = binpow(y, a, P);
  int kb = binpow(x, b, P);

  cout << "Secret key for Alice : " << ka << endl;
  cout << "Secret key for Bob   : " << kb << endl;
}

signed main()
{
  while (true)
  {
    cout << "\n===== Diffie-Hellman Key Exchange =====\n";
    cout << "1. Enter custom values\n";
    cout << "2. Exit\n";
    cout << "Enter your choice: ";
    int choice;
    cin >> choice;

    if (choice == 1)
    {
      int P, G, a, b;
      cout << "Enter prime number P: ";
      cin >> P;
      cout << "Enter primitive root G: ";
      cin >> G;
      cout << "Enter Alice's private key a: ";
      cin >> a;
      cout << "Enter Bob's private key b: ";
      cin >> b;
      diffieHellman(P, G, a, b);
    }
    else if (choice == 2)
    {
      cout << "Exiting program...\n";
      break;
    }
    else
    {
      cout << "Invalid choice. Try again.\n";
    }
  }
  return 0;
}
