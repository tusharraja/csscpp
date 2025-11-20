#include <bits/stdc++.h>
using namespace std;

vector<vector<char>> generatePlayfairKey(string key)
{
  for (char &c : key)
    c = tolower(c);
  vector<vector<char>> table(5, vector<char>(5));
  vector<int> used(26, 0);
  used['j' - 'a'] = 1; // i/j merged

  string newKey;
  for (char c : key)
  {
    if (c < 'a' || c > 'z')
      continue;
    if (c == 'j')
      c = 'i';
    if (!used[c - 'a'])
    {
      used[c - 'a'] = 1;
      newKey += c;
    }
  }
  for (char c = 'a'; c <= 'z'; ++c)
  {
    if (!used[c - 'a'])
    {
      used[c - 'a'] = 1;
      newKey += c;
    }
  }
  int k = 0;
  for (int i = 0; i < 5; i++)
    for (int j = 0; j < 5; j++)
      table[i][j] = newKey[k++];
  return table;
}

void printPlayfairMatrix(const vector<vector<char>> &table)
{
  cout << "Playfair 5x5 Key Matrix:\n";
  for (int i = 0; i < 5; i++)
  {
    for (int j = 0; j < 5; j++)
      cout << table[i][j] << ' ';
    cout << '\n';
  }
}

pair<int, int> findPos(const vector<vector<char>> &table, char c)
{
  if (c == 'j')
    c = 'i';
  for (int i = 0; i < 5; i++)
    for (int j = 0; j < 5; j++)
      if (table[i][j] == c)
        return {i, j};
  return {-1, -1};
}

string playfairProcess(string text, const vector<vector<char>> &table, bool encrypt)
{
  string p;
  for (char c : text)
  {
    if (c == ' ')
      continue;
    c = tolower(c);
    if (c == 'j')
      c = 'i';
    if (c < 'a' || c > 'z')
      continue;
    p += c;
  }
  // digraphs with padding x
  string proc;
  for (size_t i = 0; i < p.size();)
  {
    char a = p[i];
    char b = (i + 1 < p.size() ? p[i + 1] : 'x');
    if (i + 1 >= p.size() || a == b)
    {
      proc += a;
      proc += 'x';
      i += 1;
    }
    else
    {
      proc += a;
      proc += b;
      i += 2;
    }
  }
  if (proc.size() % 2)
    proc += 'x';

  string out;
  for (size_t i = 0; i < proc.size(); i += 2)
  {
    char a = proc[i], b = proc[i + 1];
    auto [r1, c1] = findPos(table, a);
    auto [r2, c2] = findPos(table, b);
    if (r1 == r2)
    {
      out += table[r1][(c1 + (encrypt ? 1 : 4)) % 5];
      out += table[r2][(c2 + (encrypt ? 1 : 4)) % 5];
    }
    else if (c1 == c2)
    {
      out += table[(r1 + (encrypt ? 1 : 4)) % 5][c1];
      out += table[(r2 + (encrypt ? 1 : 4)) % 5][c2];
    }
    else
    {
      out += table[r1][c2];
      out += table[r2][c1];
    }
  }
  return out;
}

int main()
{
  while (true)
  {
    cout << "\n=== PLAYFAIR CIPHER ===\n";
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

    string key;
    cout << "Enter key: ";
    cin >> key;
    cin.ignore();

    auto table = generatePlayfairKey(key);
    printPlayfairMatrix(table);

    string text;
    cout << "Enter text: ";
    getline(cin, text);

    if (choice == 1)
    {
      string enc = playfairProcess(text, table, true);
      cout << "Encrypted: " << enc << "\n";
    }
    else if (choice == 2)
    {
      string dec = playfairProcess(text, table, false);
      cout << "Decrypted: " << dec << "\n";
    }
    else
    {
      cout << "Invalid choice!\n";
    }
  }
  return 0;
}
