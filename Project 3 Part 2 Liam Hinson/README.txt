# Huffman Trees Part 3.

#Info: 
 Name: Liam Hinson
 Student ID: 008449409
 Repository Link: https://github.com/LiamHSSU/Project-3-Final.git

 Sources: Used AI to help me understand some parts of the project, mainly how to properly   increment the values for the encoding parts of the word. Other than that, a majority of the project was easy to do thanks to the lab in which we practices Huffman trees.

 Approach: Simple traversal down the Huffman Tree to encode the values at each node. To build
the Huffman itself I used the same methodology we did in Lab to find me and compare with next min and see which "won" then combined until a tree was completed
 

 Testing: At first I was getting only have of the tests correct, but then found the issue was with some conflicting logic inside my buildFromCounts, after I resolved it the tests all passed.
I also have the system outputting the ordering of what the file should look like on the inside just for my sanity checks to see if my logic was correct from before. Maybe I might've had weird logic in my writing to the .hdr that I accidentally fixed in my attempt to check every nook and cranny for errors, but it's resolved properly now.

