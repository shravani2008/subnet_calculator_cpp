#include <iostream> // include input-output library
#include <sstream>  // include string stream library
#include <vector>   // include vector library
#include <string>   // include string library
using namespace std; // use standard namespace

// Convert dotted string to integer
bool convertDottedToInt(const string &str, unsigned int &ip) {
    vector<string> parts; // store octets
    string part; // temporary string for octet
    for (char c : str) { // loop through each character
        if (c == '.') { parts.push_back(part); part.clear(); } // if dot, store octet
        else part.push_back(c); // else keep adding char to octet
    }
    parts.push_back(part); // push last octet
    if (parts.size() != 4) return false; // must have 4 octets

    ip = 0; // initialize ip
    for (int i = 0; i < 4; i++) { // loop for each octet
        if (parts[i].empty()) return false; // empty octet invalid
        int octet = stoi(parts[i]); // convert string to integer
        if (octet < 0 || octet > 255) return false; // check range 0-255
        ip = (ip << 8) | (unsigned int)octet; // shift left and combine octets
    }
    return true; // valid ip
}

// Convert integer to dotted string
string convertIntToDotted(unsigned int ip) {
    ostringstream oss; // output string stream
    oss << ((ip >> 24) & 255) << "." << ((ip >> 16) & 255) << "." << ((ip >> 8) & 255) << "." << (ip & 255); // extract each byte
    return oss.str(); // return dotted string
}

// Convert integer to binary string
string convertIntToBinary(unsigned int ip) {
    string s; // store binary string
    for (int i = 31; i >= 0; i--) { // loop from bit 31 to 0
        s.push_back(((ip >> i) & 1) ? '1' : '0'); // add 1 or 0
        if (i % 8 == 0 && i != 0) s.push_back(' '); // add space after each byte
    }
    return s; // return binary string
}

// Convert prefix to subnet mask
unsigned int prefixToMask(int prefix) {
    if (prefix < 0) prefix = 0; // minimum prefix 0
    if (prefix > 32) prefix = 32; // maximum prefix 32
    if (prefix == 0) return 0u; // /0 mask is 0
    return (prefix == 32) ? 0xFFFFFFFFu : (~0u << (32 - prefix)); // calculate mask
}

// Count usable hosts
unsigned long long countUsableHosts(int prefix) {
    if (prefix >= 31) return 0; // /31 and /32 special cases
    unsigned long long total = (1ULL << (32 - prefix)); // total addresses
    return (total <= 2) ? 0 : total - 2; // subtract network and broadcast
}

int main() {
    cout << "Simple IP Subnet Calculator" << endl; // title
    cout << "Enter IP with prefix (example: 192.168.1.1/24)" << endl; // instruction
    cout << "Type q to quit" << endl; // quit instruction

    while (true) { // loop for multiple inputs
        cout << "Input: "; // prompt
        string input; // store input
        getline(cin, input); // read input
        if (input == "q" || input == "Q") break; // quit if q
        if (input.empty()) continue; // skip empty input

        size_t pos = input.find('/'); // find slash
        if (pos == string::npos) { // no slash found
            cout << "Please enter in format ip/prefix" << endl; // error
            continue;
        }

        string ipStr = input.substr(0, pos); // get ip string
        string prefixStr = input.substr(pos + 1); // get prefix string

        unsigned int ip; // store ip integer
        if (!convertDottedToInt(ipStr, ip)) { // convert string to int
            cout << "Invalid IP" << endl; // invalid ip
            continue;
        }

        int prefix = stoi(prefixStr); // convert prefix to integer
        if (prefix < 0 || prefix > 32) { // check valid prefix
            cout << "Invalid prefix" << endl; // error
            continue;
        }

        unsigned int mask = prefixToMask(prefix); // calculate mask
        unsigned int network = ip & mask; // calculate network address
        unsigned int broadcast = network | (~mask); // calculate broadcast address

        cout << "---------------------------" << endl; // separator
        cout << "IP Address: " << convertIntToDotted(ip) << endl; // print ip
        cout << "IP Binary:  " << convertIntToBinary(ip) << endl; // print binary
        cout << "Subnet Mask: " << convertIntToDotted(mask) << " ( /" << prefix << " )" << endl; // print mask
        cout << "Mask Binary: " << convertIntToBinary(mask) << endl; // print mask binary
        cout << "Network: " << convertIntToDotted(network) << endl; // print network
        cout << "Broadcast: " << convertIntToDotted(broadcast) << endl; // print broadcast

        if (prefix <= 30) { // normal host addresses
            unsigned int firstHost = network + 1; // first usable host
            unsigned int lastHost = broadcast - 1; // last usable host
            cout << "First Host: " << convertIntToDotted(firstHost) << endl; // print first host
            cout << "Last Host:  " << convertIntToDotted(lastHost) << endl; // print last host
        } else if (prefix == 31) { // point to point
            cout << "Note: /31 used for point to point links" << endl; // info
        } else { // /32
            cout << "Note: /32 single host only" << endl; // info
        }

        cout << "Usable Hosts: " << countUsableHosts(prefix) << endl; // print usable hosts
        cout << "---------------------------" << endl; // separator
    }

    return 0; // end program
}
