#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>
using namespace std;

vector<string> tokenize(string text, bool lowercase) {
    vector<string> words;
    string word = "";

    for (char c : text) {
        // 소문자 변환
        if (lowercase) {
            c = tolower(c);
        }

        if (c == ' ' || c == '\n' || c == '\t') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}

class Document {
public:
    string filename;
    vector<string> words;
    vector<double> tfVector;
    double similarity;

    Document(string filename) {
        this->filename = filename;
        similarity = 0.0;
    }

    void load(bool lowercase) {
        ifstream file(filename);

        if (!file)
            throw runtime_error("파일을 열 수 없습니다: " + filename);

        string text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        words = tokenize(text, lowercase);
        file.close();
    }
};

int findWord(const vector<string>& vocabulary, string word) {
    for (int i = 0; i < vocabulary.size(); i++) {
        if (vocabulary[i] == word)
            return i;
    }
    return -1;
}

vector<string> buildVocabulary(const vector<Document>& documents) {
    vector<string> vocabulary;

    for (const Document& doc : documents) {
        for (string word : doc.words) {
            if (findWord(vocabulary, word) == -1)
                vocabulary.push_back(word);
        }
    }

    return vocabulary;
}

// TF = 문서 내 특정 단어 출현 횟수/문서 내 총 단어 수
vector<double> makeTFVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words) {
        int index = findWord(vocabulary, word);
        if (index != -1)
            tf[index]++;
    }
    return tf;
}

// Binary Vector 함수 (단어 있는지/없는지)
vector<double> makeBinaryVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> binary(vocabulary.size(), 0.0);

    for (string word : words) {
        int index = findWord(vocabulary, word);
        if (index != -1) 
            binary[index] = 1.0;
    }

    return binary;
}

// Smoothing TF Vector
vector<double> makeSmoothingTFVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> tf = makeTFVector(words, vocabulary);

    for (int i = 0; i < tf.size(); i++) {
        if (tf[i] > 0)
            tf[i] = 1.0 + log(tf[i]);
    }

    return tf;
}

// IDF = Log(총 문서의 개수/특정 단어가 출현한 문서의 개수)
vector<double> makeIDFVector(const vector<Document>& documents, const vector<string>& vocabulary) {
    vector<double> idf(vocabulary.size(), 0.0);

    for (int i = 0; i < vocabulary.size(); i++) {
        int df = 0;

        for (const Document& doc : documents) {
            if (findWord(doc.words, vocabulary[i]) != -1)
                df++;
        }

        if (df > 0) {
            idf[i] = log10((double)documents.size() / df);
        }
    }

    return idf;
}

//TF-IDF = TF X IDF
vector<double> makeTFIDFVector(const vector<string>& words, const vector<string>& vocabulary, const vector<double>& idf) {
    vector<double> tf = makeTFVector(words, vocabulary);

    if (words.empty())
        return tf;

    for (int i = 0; i < tf.size(); i++) {
        // TF 계산
        tf[i] = tf[i] / words.size();
        // TF-IDF 계산
        tf[i] = tf[i] * idf[i];
    }

    return tf;
}

double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (int i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}

void printVector(const vector<double>& v) {
    cout << "[ ";

    for (double value : v)
        cout << value << " ";

    cout << "]" << endl;
}

int main() {
    try {
        // 벡터 표현 방식 선택
        int mode;

        cout << "1. Count Vector" << endl;
        cout << "2. Binary Vector" << endl;
        cout << "3. Smoothing TF Vector" << endl;
        cout << "4. TF-IDF Vector" << endl;

        cout << endl;
        cout << "벡터 표현 방식 선택: ";
        cin >> mode;

        // 전처리 방식 선택
        int preprocess;
        bool lowercase = false;

        cout << endl;
        cout << "1. 소문자 변환" << endl;
        cout << "2. 소문자 변환 안함" << endl;

        cout << endl;
        cout << "전처리 방식 선택: ";
        cin >> preprocess;

        cin.ignore(10000, '\n');

        if (preprocess == 1) {
            lowercase = true;
        }

        vector<Document> documents;

        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));

        for (Document& doc : documents)
            doc.load(lowercase);

        vector<string> vocabulary = buildVocabulary(documents);

        // idf 벡터
        vector<double> idf = makeIDFVector(documents, vocabulary);

        cout << "Vocabulary" << endl;
        cout << "[ ";

        for (string word : vocabulary)
            cout << word << " ";
        cout << "]" << endl;

        // 선택한 방식에 따라 벡터 방식 선택
        for (Document& doc : documents) {
            if (mode == 1) {
                doc.tfVector = makeTFVector(doc.words, vocabulary);
            }
            else if (mode == 2) {
                doc.tfVector = makeBinaryVector(doc.words, vocabulary);
            }
            else if (mode == 3) {
                doc.tfVector = makeSmoothingTFVector(doc.words, vocabulary);
            }
            else if (mode == 4) {
                doc.tfVector = makeTFIDFVector(doc.words, vocabulary, idf);
            }
        }

        cout << endl;
        cout << "Document Vectors" << endl;

        for (Document& doc : documents) {
            cout << doc.filename << " ";
            printVector(doc.tfVector);
        }

        cout << endl;
        cout << "검색어를 입력하세요: ";

        string query;
        getline(cin, query);

        vector<string> queryWords = tokenize(query, lowercase);

        // 선택한 방식에 따라 검색어 벡터 생성
        vector<double> queryVector;

        if (mode == 1) {
            queryVector = makeTFVector(queryWords, vocabulary);
        }
        else if (mode == 2) {
            queryVector = makeBinaryVector(queryWords, vocabulary);
        }
        else if (mode == 3) {
            queryVector = makeSmoothingTFVector(queryWords, vocabulary);
        }
        else if (mode == 4) {
            queryVector = makeTFIDFVector(queryWords, vocabulary, idf);
        }

        cout << "Query Vector ";
        printVector(queryVector);

        cout << endl;
        cout << "Search Result" << endl;

        for (Document& doc : documents) {
            doc.similarity = cosineSimilarity(queryVector, doc.tfVector);

            cout << doc.filename << " : " << doc.similarity << endl;
        }

        int bestIndex = 0;

        for (int i = 1; i < documents.size(); i++) {
            if (documents[i].similarity >
                documents[bestIndex].similarity)
                bestIndex = i;
        }

        cout << endl;
        cout << "가장 유사한 문서: " << documents[bestIndex].filename << endl;
        cout << "유사도: " << documents[bestIndex].similarity << endl;
    }
    catch (const exception& e) {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}