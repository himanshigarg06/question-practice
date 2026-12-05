class Solution {
public:
    string resultingString(string s) {
        string st = "";

        for(int i = 0; i < s.length(); i++) {
            if(!st.empty()) {
                int a = st.back() - 'a';
                int b = s[i] - 'a';

                if(abs(a - b) == 1 || abs(a - b) == 25) {
                    st.pop_back();
                }
                else {
                    st.push_back(s[i]);
                }
            }
            else {
                st.push_back(s[i]);
            }
        }

        return st;
    }
};
