#include "parser/parser.h"

using json = nlohmann::json;
const char* Tran = "TransferParams";
const char* Id = "id";
const char* Type = "Type";
const char* BufSz = "BufferSize";
const char* PacSz = "PackageSize";
const char* AddPar = "AdditionalParams";
const char* Time = "time";

Parser Parser::parse(const std::string& filename){
	Parser res; //Переменная с результатом
	std::ifstream file (filename); //Чтение файла
	if (!file.is_open()){ //Проверка на ошибку
		std::cout << "File didn't open" << std::endl;
		exit(1);
	}
	json j;
	file >> j; //Запись файла в переменную для парсинга
	
		res.par.id = j[Tran][Id].get<std::size_t>();
		if (j[Tran][Type].get<std::size_t>() == 0) res.par.type = TransferParams::Type::single;
		else if (j[Tran][Type].get<std::size_t>() == 1) res.par.type = TransferParams::Type::loop;
		else {std::cout << "Wrong type" << std::endl; exit(2);}
		res.par.bufferSize = j[Tran][BufSz].get<std::size_t>();
		res.par.packageSize = j[Tran][PacSz].get<std::size_t>();

		res.add = j[AddPar][Time].get<std::size_t>();
	
	
	return res;
}

