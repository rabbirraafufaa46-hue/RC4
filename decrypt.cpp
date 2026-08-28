#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>

using namespace std;

vector<uint8_t> rc4(const vector<uint8_t>& data, const string& key) {
    vector<uint8_t> S(256);

    for (int i = 0; i < 256; i++)
        S[i] = i;

    int j = 0;

    for (int i = 0; i < 256; i++) {
        j = (j + S[i] + static_cast<unsigned char>(key[i % key.length()])) % 256;
        swap(S[i], S[j]);
    }

    vector<uint8_t> output(data.size());

    int i = 0;
    j = 0;

    for (size_t n = 0; n < data.size(); n++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;

        swap(S[i], S[j]);

        int k = S[(S[i] + S[j]) % 256];

        output[n] = data[n] ^ k;
    }

    return output;
}

int main() {
    const string filename = "file.txt";
    const string key = "MySecretKey";

    ifstream input(filename, ios::binary);

    if (!input) {
        cerr << "Could not open file.txt\n";
        return 1;
    }

    vector<uint8_t> encrypted(
        (istreambuf_iterator<char>(input)),
        istreambuf_iterator<char>()
    );

    input.close();

    vector<uint8_t> decrypted = rc4(encrypted, key);

    ofstream output(filename, ios::binary | ios::trunc);

    if (!output) {
        cerr << "Could not write file.txt\n";
        return 1;
    }

    output.write(
        reinterpret_cast<const char*>(decrypted.data()),
        decrypted.size()
    );

    output.close();

    cout << "File decrypted successfully.\n";

    return 0;
}