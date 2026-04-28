#ifndef Converters_h
#define Converters_h

class Converters {
	public:
		void DecToAny(double num, int sys);
		void BinToOct(std::string num);
		void OctToBin(std::string num);
		void BinToHex(std::string num);
		void HexToBin(std::string num);
};

#endif // Converters_h