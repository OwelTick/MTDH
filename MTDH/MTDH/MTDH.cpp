#include <exiv2/exiv2.hpp>
#include <string>
#include <iostream>
#include <vector>
#include <thread>

struct ImageParametr {          /*парметрмы для метаданных*/
	std::string model;
	std::string make;
	std::string ISO;
	std::string Software;
	std::string GeoLatitude;
	std::string GeoLongitude;
	std::string path;
	std::string Datetime;
};

struct DataTeg {               /*теги для комманд библиотеки*/
	const std::string key;
	const std::string teg;
};

const std::vector<DataTeg> Tags_mass = {    /*список комманд библиотеки*/
	{"Exif.Image.Model", "modelT"},
	{"Exif.Image.Make", "makeT"},
	{"Exif.Image.Software", "POT"},
	{"Exif.Photo.ISOSpeedRatings","ISOT"},
	{"Exif.GPSInfo.GPSLatitude","GeolatitT"},
	{"Exif.GPSInfo.GPSLongitude","GeolongT"},
	{"Exif.Image.DateTime"},
};

class IImage { 

public:
	virtual ~IImage() = default;
	void ImageRead()                                                                /*создание потоков для оптимизации процесса*/
	{
		std::thread pT(&IImage::Process, this);
		if (pT.joinable()) {
			pT.join();
		}
	}
	static int coutn;
	ImageParametr imageparametr;

	bool NULLMetaDataIf(const Exiv2::ExifData& exm) {                                 /*проверка на пустые метаданные*/
		if (exm.empty())
		{
			++coutn;
			return true;
		}
		return false;
	}

	void ReadTegs(const Exiv2::ExifData& EXM, const std::string& namespaceteg ) {    /*анализ ключа и тега для найденных метаданных*/

		for (const auto& l : Tags_mass) {
			if (l.teg != namespaceteg) continue;

			auto falldata = EXM.findKey(Exiv2::ExifKey(l.key));

		    if (falldata == EXM.end()) { return; }

			std::string value = falldata->toString();
			std::cout << namespaceteg << ": " << value << "\n";

			if (namespaceteg == "modelT") imageparametr.model = value;                     /*проверка на комманду библиотеки*/
			else if (namespaceteg == "makeT") imageparametr.make = value;
			else if (namespaceteg == "ISOT") imageparametr.ISO = value;
			else if (namespaceteg == "GeolatitT") imageparametr.GeoLatitude = value;
			else if (namespaceteg == "GeolongT") imageparametr.GeoLongitude = value;
			else if (namespaceteg == "POT") imageparametr.Software = value;
			else if (namespaceteg == "DateTimeT") imageparametr.Datetime = value;

			return;
		}
	}

private:
	void Process()                                                                    /*основной процесс парсинга метаданных*/
	{
		try {
			auto img = Exiv2::ImageFactory::open(imageparametr.path);

			OpenImage(*img);

			auto EXmetadata = img->exifData();
			if (NULLMetaDataIf(EXmetadata)) return;
			ImageWrite(EXmetadata);
		}
		catch (const Exiv2::Error& Msg) { std::cout << "Ошибка: " << Msg.what(); }
	}

protected: 
    virtual void ImageWrite(const Exiv2::ExifData& EXM) = 0;                               /* методы для вывода и извлечения метаданных*/
	void OpenImage(Exiv2::Image& image) {image.readMetadata();}
};

int IImage::coutn = 0;

class ImageModel : public IImage {                                                    /*модель телефона*/

public:
	std::string TEG_NAME;

protected:
	void ImageWrite(const Exiv2::ExifData& EXM) override {
		ReadTegs(EXM, TEG_NAME);
	}
};

class ImageISO : public IImage {                                                      /*модель ISO у телефона*/
public:
	std::string TEG_NAME;

protected:
	void ImageWrite(const Exiv2::ExifData& EXM) override {
		ReadTegs(EXM, TEG_NAME);
	}
};

class ImageMake : public IImage {                                                     /*марка телефона*/
public:
	std::string TEG_NAME;

protected:
	void ImageWrite(const Exiv2::ExifData& EXM) override {
		ReadTegs(EXM, TEG_NAME);
	}
};

class ImageGeoLocate : public IImage {                                               /*геолокация местонахождения телефона*/
public:
	std::string TEG_NAME1;
	std::string TEG_NAME2;

protected:
	void ImageWrite(const Exiv2::ExifData& EXM) override {
		ReadTegs(EXM, TEG_NAME1);
		ReadTegs(EXM, TEG_NAME2);
	}
};

class ImageSoftware : public IImage {                                                /*software для телефона*/
public:
	std::string TEG_NAME;

protected:
	void ImageWrite(const Exiv2::ExifData& EXM) override {
		ReadTegs(EXM, TEG_NAME);
	}
};

class DataTime : public IImage {                                                    /*DateTime для времени на телефоне*/
public:
	std::string TEG_NAME;

protected:
	void ImageWrite(const Exiv2::ExifData& EXM) override {
		ReadTegs(EXM, TEG_NAME);
	}
};

int main() {

	setlocale(LC_ALL, "ru");
	ImageModel optionmodel;
	ImageMake optionmake;
	ImageISO optioniso;
	ImageGeoLocate optiongeolocation;
	ImageSoftware optionsoftware;
	DataTime optiondatetime;

	std::string path;
	std::cout << "Введите путь к фото: ";
	std::getline(std::cin, path);

	IImage::coutn = 0;

	optionmake.imageparametr.path = path; 
	optionmake.TEG_NAME = "makeT"; 
	optionmake.ImageRead();

	optionmodel.imageparametr.path = path; 
	optionmodel.TEG_NAME = "modelT"; 
	optionmodel.ImageRead();

	optioniso.imageparametr.path = path; 
	optioniso.TEG_NAME = "ISOT"; 
	optioniso.ImageRead();

	optiongeolocation.imageparametr.path = path; 
	optiongeolocation.TEG_NAME1 = "GeolongT"; 
	optiongeolocation.TEG_NAME2 = "GeolatitT";  
	optiongeolocation.ImageRead();

	optionsoftware.imageparametr.path = path; 
	optionsoftware.TEG_NAME = "POT"; 
	optionsoftware.ImageRead();

	optiondatetime.imageparametr.path = path;
	optiondatetime.TEG_NAME = "DateTimeT";
	optiondatetime.ImageRead();

	if (IImage::coutn == 6) {
		std::cout << "Метаданных вообще нет";
	}
}
