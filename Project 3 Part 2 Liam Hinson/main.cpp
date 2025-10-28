#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>



#include "Scanner.hpp"
#include "utils.hpp"
#include "BST.h"
#include "PriorityQueue.h"
#include "Huffman.h"


int main(int argc, char *argv[]) {

    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>\n";
        return 1;
    }

    const std::string dirName = "input_output";
    std::filesystem::path inputPath(argv[1]);

    if (!inputPath.has_parent_path()) {
        inputPath = std::filesystem::path(dirName) / inputPath;
    }

    const std::string inputFileName = inputPath.string();
    const std::string inputFileBaseName = baseNameWithoutTxt(inputPath.filename().string());


    const std::string wordTokensFileName = dirName + "/" + inputFileBaseName + ".tokens";
    const std::string freqFileName   = dirName + "/" + inputFileBaseName + ".freq";


    // The next several if-statement make sure that the input file, the directory exist
    // and that the output file is writeable.
     if( error_type status; (status = regularFileExistsAndIsAvailable(inputFileName)) != NO_ERROR )
        exitOnError(status, inputFileName);


    if (error_type status; (status = directoryExists(dirName)) != NO_ERROR )
        exitOnError(status, dirName);

    if (error_type status; (status = canOpenForWriting(wordTokensFileName)) != NO_ERROR)
        exitOnError(status, wordTokensFileName);


    std::vector<std::string> words;
    namespace fs = std::filesystem;
    fs::path tokensFilePath(wordTokensFileName); // create a file system path using the output file.

    auto fileToWords = Scanner(inputFileName);
    if( error_type status; (status = fileToWords.tokenize(words)) != NO_ERROR)
	    exitOnError(status, inputFileName);

    if (error_type status; (status = writeVectorToFile(wordTokensFileName, words)) != NO_ERROR)
        exitOnError(status, wordTokensFileName);

    BinSearchTree bst;
    std::size_t i = 0;
    while(i < words.size()) {
    bst.insert(words.at(i));
    i++;
    }

    std::vector<std::pair<std::string,int>> entries;
    bst.inorderCollect(entries);

    std::size_t totalTokens = words.size();
    std::size_t uniqueWords = bst.size();
    unsigned bstHeight = bst.height();
    int minFreq = 0;
    int maxFreq = 0;

    if (uniqueWords != 0) {
        minFreq = entries[0].second;
        maxFreq = entries[0].second;
        std::size_t k = 1;
        while (k < entries.size()) {
            if (entries[k].second < minFreq) minFreq = entries[k].second;
            if (entries[k].second > maxFreq) maxFreq = entries[k].second;
            k = k + 1;
        }
    }

    std::cout << "BST height: "       << bstHeight   << "\n";
    std::cout << "BST unique words: " << uniqueWords << "\n";
    std::cout << "Total tokens: "     << totalTokens << "\n";
    std::cout << "Min frequency: "    << minFreq     << "\n";
    std::cout << "Max frequency: "    << maxFreq     << "\n";

    std::vector<TreeNode*> leaves;
    leaves.reserve(entries.size());
    i = 0;
    while (i < entries.size()) {
        TreeNode* n = new TreeNode(entries[i].first, entries[i].second, entries[i].first);
        n->freq = static_cast<std::size_t>(entries[i].second);
        leaves.push_back(n);
        i = i + 1;
    }

    PriorityQueue pq(leaves);
    std::vector<TreeNode*> ascending;
    ascending.reserve(pq.size());
    while (!pq.empty()) {
        TreeNode* m = pq.extractMin();
        ascending.push_back(m);
    }

    std::ofstream ofs(freqFileName.c_str(), std::ios::out | std::ios::trunc);
    if (!ofs) exitOnError(UNABLE_TO_OPEN_FILE_FOR_WRITING, freqFileName);

    std::size_t count = ascending.size();
    while (count > 0) {
        count = count - 1;
        const TreeNode* t = ascending[count];
        ofs << std::setw(10) << static_cast<int>(t->freq) << ' ' << t->word << '\n';
    }

    if (!ofs) {
        ofs.close();
        exitOnError(FAILED_TO_WRITE_FILE, freqFileName);
    }
    ofs.close();

    HuffmanTree huff = HuffmanTree::buildFromCounts(entries);

    leaves.clear();
    leaves.shrink_to_fit();
    entries.clear();
    entries.shrink_to_fit();

    std::vector<std::pair<std::string, std::string>> codes;
    huff.assignCodes(codes);

    // to check output

    std::cout << "\n===== Huffman Codebook =====\n";
    for (const auto& [word, code] : codes) {
        std::cout << std::setw(15) << std::left << word << " -> " << code << "\n";
    }
    std::cout << "=============================\n\n";

    std::filesystem::path hdrPath = std::filesystem::path(dirName) / (inputFileBaseName + ".hdr");
    std::ofstream hdrOut(hdrPath);
    if (!hdrOut) {
        exitOnError(UNABLE_TO_OPEN_FILE_FOR_WRITING, hdrPath.string());
    }

    error_type hdrStatus = huff.writeHeader(hdrOut);
    hdrOut.close();
    if (hdrStatus != NO_ERROR) {
        exitOnError(hdrStatus, hdrPath.string());
        std::cout << "Wrote: " << hdrPath << std::endl;
    }

    std::filesystem::path codePath = std::filesystem::path(dirName) / (inputFileBaseName + ".code");
    std::ofstream codeOut(codePath);
    if (!codeOut) {
        exitOnError(UNABLE_TO_OPEN_FILE_FOR_WRITING, codePath.string());
    }

    error_type codeStatus = huff.encode(words, codeOut, 80);
    codeOut.close();
    if (codeStatus != NO_ERROR) {
        exitOnError(codeStatus, codePath.string());
        std::cout << "Wrote: " << codePath << std::endl;
    }

    std::cout << "Huffman tree built: header=" << hdrPath.filename()
              << " code=" << codePath.filename() << "\n";


    std::size_t j = 0;
    while (j < ascending.size()) {
        delete ascending[j];
        j++;
    }


    return 0;
}


