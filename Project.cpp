#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//2.Frequency Table
void FrequencyTable(FILE* file, int BufferSize, int Frequency[]) {

	//first it initializes the frequency array to 0
	for (int i = 0; i < 256; i++)
	{
		Frequency[i] = 0;
	}

	//we create a dynamically new buffer with the size given by the parameter
	//its unsigned char because the byte value is between 0 255
	unsigned char* NewBuffer = new unsigned char[BufferSize];


	//handling if ithe new buffer is not initialized
	if (!NewBuffer)
	{
		printf("Buffer Is Not Initialized\n");
		return;
	}

	//sizet is known to be used when dealing with fread,malloc
	// 2.size_t avoids negative values
	// 3.Matches Most standard library functions
	size_t BytesRead;


	//new buffer is the pointer to store the data read
	// 1: is the size of each element in bytes
	//buffer size is the elements to be read
	//file is the stream used to read data from
	BytesRead = fread(NewBuffer, 1, BufferSize, file);

	//when the file is all read it gives a 0
	while (BytesRead > 0)
	{
		for (size_t i = 0; i < BytesRead; i++)
		{
			Frequency[NewBuffer[i]]++;
		}

		BytesRead = fread(NewBuffer, 1, BufferSize, file);
	}
	//need to free it beacuse of memeory leak and all the data required is stored in the frequency array
	delete[]NewBuffer;
}

//Displaying the Frequency Table
void DisplayFrequencyTable(int Frequency[]) 
{

	printf("ASCII | Char | Frequency\n");
	printf("-------------------------\n");

	for (int i = 0; i < 256; i++)
	{
		if (Frequency[i] > 0)
		{
			// printable ASCII characters
			if (i >= 32 && i <= 126)
			{
				printf("%5d |  '%c' | %d\n", i, i, Frequency[i]);
			}
			// non-printable characters
			else
			{
				printf("%5d |  --- | %d\n", i, Frequency[i]);
			}
		}
	}
}


// 2. SinglyLinkedList and 3.basic tree
struct Node
{
	int Frequency;
	unsigned char Byte;
	Node* next;

	// 3.Binary Tree Construction

	Node* left;
	Node* right;

	// They will be used when we remove the Least Frequencies and Constructing Our HuffMan Tree

	Node(unsigned char byte = 0, int Freq = 0)
	{
		Frequency = Freq;
		Byte = byte;
		next = NULL;

		//The Binary Tree left and right nodes are already initialized to NULL

		left = NULL;
		right = NULL;
	}

	// Checking whether its a leaf node or intermediate node

	bool IsLeaf()
	{
		return left == NULL && right == NULL;
	}
};
class LinkedList
{
private:
	Node* Header;

public:
	// Constructor
	LinkedList()
	{
		Header = NULL;
	}

	//For Testing Purposes only
	void Display()
	{
		// Used for Testing if we are Inserting In Order by Frequencies

		if (Header == NULL)
		{
			 printf("Linked List Is Empty");
			return;
		}

		Node* it = Header;

		while (it != NULL)
		{
			if (it->Byte >= 1 && it->Byte <= 127)
			{
				printf("Byte: %3d ('%c')  Frequency: %d\n", it->Byte, it->Byte, it->Frequency);
			}
			else
			{
				printf("Byte: %3d ('/')  Frequency: %d\n", it->Byte, it->Frequency);
			}
			it = it->next;
		}

	}

	// This is for Inserting inOrder After Frequency Table
	void InsertInOrder(unsigned char byte, int Freq)
	{
		// In this Function we are not using the Tree left,Right nodes because we still have not implemented the Huffman Tree

		Node* new_node = new Node(byte, Freq);
		Node* it = Header;

		//if Header is NULL
		if (Header == NULL)
		{
			Header = new_node;
			return;
		}
		if (Freq <= Header->Frequency)
		{
			new_node->next = Header;
			Header = new_node;
			return;
		}

		//in the middle nodes
		while (it->next != NULL && it->next->Frequency < Freq)
		{
			it = it->next;
		}

		new_node->next = it->next;
		it->next = new_node;
	}

	// This is for inseting while There is 2 Nodes to buid Our HuffMan Tree
	void InsertInOrder(Node* Intermediate_Node)
	{
		Node* it = Header;

		if (Header == NULL)
		{
			Header = Intermediate_Node;
			return;
		}
		if (Header->Frequency >= Intermediate_Node->Frequency)
		{
			Intermediate_Node->next = Header;
			Header = Intermediate_Node;
			return;
		}

		while (it->next != NULL && it->next->Frequency < Intermediate_Node->Frequency)
		{
			it = it->next;
		}

		Intermediate_Node->next = it->next;
		it->next = Intermediate_Node;
	}


	// When Implementing The Huffman Tree We need to return the first value which is of type Node
	Node* RemoveFirst()
	{
		if (Header == NULL)
		{
			printf("The Linked List is Empty");
			return NULL;
		}

		Node* it = Header;
		Header = it->next;

		it->next = NULL;
		return it;
	}

	// Checks Wether there are 2 nodes so Huffman Tree Implementation Can Happen
	bool IsTwoNodes()
	{
		return Header && Header->next;
	}
};



// 4.Huffman tree implemented using type Node because of the Leaf Nodes: Left and Right
Node* HuffManTreeImplementation(LinkedList* PriorityQeue)
{
	while (PriorityQeue->IsTwoNodes())
	{
		// First we set the Leaf Nodes

		Node* left = PriorityQeue->RemoveFirst();
		Node* right = PriorityQeue->RemoveFirst();

		// Second the Parent Node should carry the total Frequency of both childs Nodes

		int TotalFrequency = left->Frequency + right->Frequency;

		Node* Intermediate_Node = new Node(0, TotalFrequency);

		Intermediate_Node->left = left;
		Intermediate_Node->right = right;

		PriorityQeue->InsertInOrder(Intermediate_Node);
	}
	return PriorityQeue->RemoveFirst();
}


// 5.Code Map Generator
void CodeGenerator(Node* Root, int depth, char* HuffManTable[], char* codeword)
{
	//if tree is empty
	if (Root == NULL)
	{
		return;
	}
	//when we traverse the tree and find the leaf node
	if (Root->IsLeaf())
	{
		codeword[depth] = '\0';
		HuffManTable[Root->Byte] = new char[depth + 1];
		strcpy(HuffManTable[Root->Byte], codeword);
		return;
	}

	//traversing left
	codeword[depth] = '0';
	CodeGenerator(Root->left, depth + 1, HuffManTable, codeword);

	//traversing right
	codeword[depth] = '1';
	CodeGenerator(Root->right, depth + 1, HuffManTable, codeword);

}
void MappingOurTree(Node* Root, char* HuffManTable[])
{
	//used in the Introduction to Algorithms by Cormen, Leiserson, Rivest, and Stein 3rd edition 16.3 Huffman Part
	char codeword[256];

	//initialize all the characters to 0
	for (int i = 0;i < 256;i++)
	{
		HuffManTable[i] = 0;
	}

	CodeGenerator(Root, 0, HuffManTable, codeword);
}

//Display the code Generated table
void DisplayCodes(char* HuffManTable[])
{
	printf("ASCII | Char | Code\n");
	printf("--------------------\n");

	for (int i = 0; i < 256; i++)
	{
		if (HuffManTable[i] != NULL)
		{
			if (i >= 32 && i <= 126)
				printf("%5d |  '%c' | %s\n", i, i, HuffManTable[i]);
			else
				printf("%5d |  --- | %s\n", i, HuffManTable[i]);
		}
	}
}

//Code Saved in .cod extension file
void SaveCodeToFile(const char* inputFileName, char* HuffManTable[])
{
	char codeFileName[300];
	strcpy(codeFileName, inputFileName);

	// change extension to .cod
	char* extension = strrchr(codeFileName, '.');
	if (extension != NULL)
		strcpy(extension, ".cod");
	else
		strcat(codeFileName, ".cod");

	FILE* codeFile = fopen(codeFileName, "w");
	if (codeFile == NULL)
	{
		printf("Cannot create code file\n");
		return;
	}

	// write each character and its Huffman code
	for (int AsciiValue = 0; AsciiValue < 256; AsciiValue++)
	{
		if (HuffManTable[AsciiValue] != NULL)
		{
			fprintf(codeFile, "%d %s\n",AsciiValue,HuffManTable[AsciiValue]);
		}
	}

	fclose(codeFile);
}


// 6. Compression
void Compression(char* HuffManTable[], char* FileName)
{
	// create output file name with .com extension
	char CompressedFile[256];
	strcpy(CompressedFile, FileName);

	char* extension = strrchr(CompressedFile, '.');
	if (extension != NULL)
		strcpy(extension, ".com");
	else
		strcat(CompressedFile, ".com");

	// open compressed file in binary write mode
	FILE* compressedFile = fopen(CompressedFile, "wb");
	if (compressedFile == NULL)
	{
		printf("Failed to open compressed file\n");
		return;
	}

	// open original file in binary read mode
	FILE* originalFile = fopen(FileName, "rb");
	if (originalFile == NULL)
	{
		printf("Failed to open original file\n");
		fclose(compressedFile);
		return;
	}

	unsigned char Data = 0;   // stores 8 bits
	int Count = 0;            // number of bits currently stored

	int byteRead;
	while ((byteRead = fgetc(originalFile)) != EOF)
	{
		char* Code = HuffManTable[byteRead];

		for (int i = 0; Code[i] != '\0'; i++)
		{
			Data <<= 1;   // shift left to make room

			if (Code[i] == '1')
			{
				Data += 1;   // set LSB using addition
			}
			// if Code[i] == '0', add nothing

			Count++;

			// when we have a full byte
			if (Count == 8)
			{
				fputc(Data, compressedFile);
				Data = 0;
				Count = 0;
			}
		}
	}

	// handle remaining bits (pad with zeros on the right)
	if (Count > 0)
	{
		Data <<= (8 - Count);
		fputc(Data, compressedFile);
	}

	fclose(originalFile);
	fclose(compressedFile);

	printf("File compressed successfully: %s\n", CompressedFile);
}



//7.Decompression

void InsertCodeIntoHuffmanTree(Node* rootNode,unsigned char decodedByte,const char* huffmanCode)
{
	Node* currentNode = rootNode;

	for (int i = 0; huffmanCode[i] != '\0'; i++)
	{
		if (huffmanCode[i] == '0')
		{
			if (currentNode->left == NULL)
				currentNode->left = new Node(0, 0);

			currentNode = currentNode->left;
		}
		else // '1'
		{
			if (currentNode->right == NULL)
				currentNode->right = new Node(0, 0);

			currentNode = currentNode->right;
		}
	}

	// store the byte at the leaf
	currentNode->Byte = decodedByte;
	currentNode->left = NULL;
	currentNode->right = NULL;
}
Node* BuildHuffmanTreeFromCodeFile(const char* codeFileName)
{
	FILE* codeFile = fopen(codeFileName, "r");
	if (codeFile == NULL)
	{
		printf("Failed to open code file: %s\n", codeFileName);
		return NULL;
	}

	Node* rootNode = new Node(0, 0);

	int asciiValue;
	char huffmanCode[300];

	while (fscanf(codeFile, "%d %299s", &asciiValue, huffmanCode) == 2)
	{
		InsertCodeIntoHuffmanTree(rootNode,
			(unsigned char)asciiValue,
			huffmanCode);
	}

	fclose(codeFile);
	return rootNode;
}
void Decompression(const char* compressedFileName)
{
	// open compressed file
	FILE* compressedFile = fopen(compressedFileName, "rb");
	if (compressedFile == NULL)
	{
		printf("Failed to open compressed file.\n");
		return;
	}

	// build code file name (.cod)
	char codeFileName[256];
	strcpy(codeFileName, compressedFileName);

	char* extension = strrchr(codeFileName, '.');
	if (extension != NULL)
		strcpy(extension, ".cod");
	else
		strcat(codeFileName, ".cod");

	// rebuild Huffman tree from .cod
	Node* huffmanRoot = BuildHuffmanTreeFromCodeFile(codeFileName);
	if (huffmanRoot == NULL)
	{
		fclose(compressedFile);
		return;
	}

	// create output file name
	char outputFileName[256];
	strcpy(outputFileName, compressedFileName);

	char* outExtension = strrchr(outputFileName, '.');
	if (outExtension != NULL)
		*outExtension = '\0';

	strcat(outputFileName, ".txt");

	FILE* outputFile = fopen(outputFileName, "wb");
	if (outputFile == NULL)
	{
		printf("Failed to create output file.\n");
		fclose(compressedFile);
		return;
	}

	// decode bits from compressed file
	Node* currentNode = huffmanRoot;
	int compressedByte;

	while ((compressedByte = fgetc(compressedFile)) != EOF)
	{
		for (int bitPosition = 7; bitPosition >= 0; bitPosition--)
		{
			int currentBit = ((unsigned char)compressedByte >> bitPosition) & 1;

			if (currentBit == 0)
				currentNode = currentNode->left;
			else
				currentNode = currentNode->right;

			if (currentNode->IsLeaf())
			{
				fputc(currentNode->Byte, outputFile);
				currentNode = huffmanRoot;
			}
		}
	}

	fclose(compressedFile);
	fclose(outputFile);

	printf("Decompression completed successfully.\n");
	printf("Output file: %s\n", outputFileName);
}






//File Input & Main
int main()
{
	//FileName to enter or file that needs to be compressed
	//buffer size used to read chunks of data
	//frequency array to hold the freqeuncy of characters
	char FileName[256];
	int BufferSize;
	int Frequency[256];

	printf("Please enter the file name: ");
	if (fgets(FileName, sizeof(FileName), stdin) == NULL)
	{
		printf("File name is not entered\n");
		return 1;
	}

	//as if there is enough space in an array of characters it put "\n" so it needs to be removed
	size_t Len = strlen(FileName);
	if (Len > 0 && FileName[Len - 1] == '\n')
	{
		FileName[Len - 1] = '\0';
	}

	//Scanning the buffer size
	printf("Please enter the buffer size: ");
	scanf_s("%d", &BufferSize);

	//Handling Errors in Buffer Size
	if (BufferSize <= 0)
	{
		printf("Invalid Buffer Size");
	}

	//A file pointer that points to our filename which will be read in binary and passed to the frequency table
	FILE* File = fopen(FileName, "rb");

	//Handling if the file cannot open
	if (!File)
	{
		printf("Cannot open file: %s\n", FileName);
		return 1;
	}

	//Calling the frequency table and passing its arguments
	FrequencyTable(File, BufferSize, Frequency);
	printf("\n");
	printf("Displaying Frequency Table\n\n");
	printf("--------------------------\n");
	DisplayFrequencyTable(Frequency);


	//Making Our PriorityQeue using linked linked
	LinkedList* PriorityQueue = new LinkedList();

	//this for loop skips all frequency characters that have a freqeuncy of 0 and insert them in order in our priority queue
	for (int i = 0; i < 256;i++)
	{
		if (Frequency[i] > 0)
		{
			PriorityQueue->InsertInOrder((unsigned char)i, Frequency[i]);
		}
	}

	//Displaying the frequency table ordered
	printf("\n\n\n");
	printf("Sorted Frequency Table\n");
	printf("----------------------\n");
	PriorityQueue->Display();

	//this creates the root node after implementing the HuffManTree
	Node* Root = HuffManTreeImplementation(PriorityQueue);


	//this is a pointer to each character for our code tables which will be used in compression and decompression
	char* HuffManTable[256];
	MappingOurTree(Root, HuffManTable);


	//Displaying the code table 
	printf("\n\n\n");
	printf("Code Generated Table\n");
	printf("----------------------\n");
	DisplayCodes(HuffManTable);

	//Saving code to file
	SaveCodeToFile(FileName, HuffManTable);

	//Calling compression 
	printf("\n");
	Compression(HuffManTable, FileName);


	//Decompressing the file
	char compressedFilePath[256];
	strcpy(compressedFilePath, FileName);

	// find the file extension in the original file name
	char* fileExtension = strrchr(compressedFilePath, '.');

	if (fileExtension != NULL)
	{
		// replace existing extension with .com
		strcpy(fileExtension, ".com");
	}
	else
	{
		// if no extension exists, append .com
		strcat(compressedFilePath, ".com");
	}

	// call decompression using the generated .com file
	Decompression(compressedFilePath);

	return 0;
}