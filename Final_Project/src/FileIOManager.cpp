#include "../include/FileIOManager.h"
#include "../include/Exceptions.h"

using namespace std;

vector<string> File_IO_Manager::split(string& line, char delimiter){
    vector<string> sep_line;
    string element;
    stringstream ss(line);

    while(std::getline(ss, element, delimiter)){
        sep_line.push_back(element);
    }

    return sep_line;
}

Linkedlist File_IO_Manager::loadLibrary(const string& filename){
    ifstream loadFile(filename);

    if(!loadFile.is_open()) throw FileNotFound("File " + filename + " couldn't be found!");

    string line;
    vector<string> songFields;
    int line_number = 1;
    getline(loadFile, line);
    if(line.empty()) throw ParsingError("File " + filename + " is empty!");
    Linkedlist linkedlist;
    while(getline(loadFile, line)){
        line_number++;
        if(line.empty()){
            continue;
        }

        songFields = split(line, ',');

        if(songFields.size() != 7) throw ParsingError("Expected header count: " + to_string(songFields.size()) + " in line " + to_string(line_number) + " !");

        try{
            int id = stoi(songFields[0]);
            string title = songFields[1];
            string artist = songFields[2];
            string album = songFields[3];
            float duration = stof(songFields[4]);
            string genre = songFields[5];
            string format = songFields[6];
            Song song(id, title, artist, album, duration, genre, format);
            linkedlist.add_back(song);

        }catch(invalid_argument& e){
            throw ParsingError("Wrong id or duration type in line " + to_string(line_number) + ": " + e.what());
        }catch(out_of_range& e){
            throw ParsingError("Out of range in line " + to_string(line_number) + ": " + e.what());
        }catch(exception& e){
            throw ParsingError("General parsing error in line " + to_string(line_number) + ": " + e.what());
        }
    }
    loadFile.close();
    return linkedlist;
}

bool File_IO_Manager::savePlaylist(Playlist& playlist, const string& filename){

    ofstream writeFile(filename);

    if(!writeFile.is_open()){
        throw FileNotFound("File " + filename + " couldn't be found");
    } 

    writeFile << "Playlist Name," << playlist.getName() << endl;
    writeFile << "Track Count," << playlist.getTrackCount() << endl;
    writeFile << "Creator," << playlist.getCreator() << endl;
    writeFile << "Creation Date," << playlist.getCreationDate() << endl;
    writeFile << "Description," << playlist.getDescription() << endl;
    writeFile << "Tag," << playlist.getTag() << endl;
    writeFile << endl;
    writeFile << "ID,Title,Artist,Album,Duration,Genre,Format" << endl;

    for(Song& song : playlist){
        try{
            writeFile << to_string(song.get_id())<< ",";
            writeFile << song.get_title() << ",";
            writeFile << song.get_artist() << ",";
            writeFile << song.get_album() << ",";
            writeFile << to_string(song.get_duration()) << ",";
            writeFile << song.get_genre() << ",";
            writeFile << song.get_fileFormat() << endl;
        }catch(invalid_argument& e){
            writeFile.close();
            throw DataExportError(e.what());
            return false;
        }catch(exception& e){
            writeFile.close();
            throw DataExportError(e.what());
            return false;
        }
    }

    writeFile.close();
    return true;
}

Playlist File_IO_Manager::loadPlaylist(const string& filename){
    ifstream loadFile(filename);

    if(!loadFile.is_open()){
        throw FileNotFound("File " + filename + " couldn't be found");
    }

    string line;
    vector<string> fields;

    getline(loadFile, line);
    int line_number = 1;
    fields = split(line, ',');
    if(fields.size() != 2) throw ParsingError("Expected field count: 2 in line " + line_number);
    string name = fields[1];

    getline(loadFile, line);
    line_number++;
    fields = split(line, ',');
    if(fields.size() != 2) throw ParsingError("Expected field count: 2 in line " + line_number);

    getline(loadFile, line);
    line_number++;
    fields = split(line, ',');
    if(fields.size() != 2) throw ParsingError("Expected field count: 2 in line " + line_number);
    string creator = fields[1];

    getline(loadFile, line);
    line_number++;
    fields = split(line, ',');
    if(fields.size() != 2) throw ParsingError("Expected field count: 2 in line " + line_number);
    string creation_date = fields[1];

    getline(loadFile, line);
    line_number++;
    fields = split(line, ',');
    if(fields.size() != 2) throw ParsingError("Expected field count: 2 in line " + line_number);
    string description = fields[1];

    getline(loadFile, line);
    line_number++;
    fields = split(line, ',');
    if(fields.size() != 2) throw ParsingError("Expected field count: 2 in line " + line_number);
    string tag = fields[1];

    getline(loadFile, line);
    line_number++;
    if(!line.empty()) throw ParsingError("Expected blank line in line " + line_number);
    
    getline(loadFile, line);
    line_number++;
    fields = split(line, ',');
    if(fields.size() != 7) throw ParsingError("Expected header count: 7 in line " + line_number);

    Playlist playlist(name, description, creation_date, creator, tag);
    while(getline(loadFile, line)){
        line_number++;
        fields = split(line, ',');
        if(fields.size() != 7) throw ParsingError("Missing fields in line " + line_number);
        try {
            int id = stoi(fields[0]);
            float duration = stof(fields[4]);
            string title = fields[1];
            string artist = fields[2];
            string album = fields[3];
            string genre = fields[5];
            string format = fields[6];
            Song song(id, title, artist, album, duration, genre, format);
            playlist.addSong(song);
        }catch (const std::invalid_argument& e) {
            throw ParsingError("Invalid number format for ID or Duration in line " + to_string(line_number) + ": " + e.what());
        }catch (const std::out_of_range& e) {
            throw ParsingError("Number out of range for ID or Duration in line " + to_string(line_number) + ": " + e.what());
        }
    }
    loadFile.close();
    return playlist;
}

bool File_IO_Manager::validateFileFormat(const string& filename){

    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Validation Error: File '" << filename << "' could not be opened." << endl;
        return false;
    }

    string line;
    vector<string> fields;
    int line_number = 1;

    try{
        auto check_line = [&](const string& expected_label, const int& expected_field_size){
            line_number++;
            if (!getline(file, line)) throw ParsingError("Missing line for " + expected_label);
            fields = split(line, ',');
            if(expected_field_size != fields.size()) throw ParsingError("Expected field count: " + expected_label);
            if(!fields.empty() && fields[0] != expected_label) throw ParsingError("Mismatched label for " + expected_label);
        };

        check_line("Playlist Name", 2);
        check_line("Track Count", 2);
        check_line("Creator", 2);
        check_line("Creation Date", 2);
        check_line("Description", 2);
        check_line("Tag", 2);

        if(!getline(file, line)) throw ParsingError("Missing line");
        if(!line.empty()) throw ParsingError("Empty line is expected");

        line_number++;
        if(!getline(file, line)) throw ParsingError("Missing header line");
        fields = split(line, ',');
        if(fields.size() != 7) throw ParsingError("Expected header count 7");

        if (fields[0] != "ID" || fields[1] != "Title" || fields[2] != "Artist" ||
            fields[3] != "Album" || fields[4] != "Duration" || fields[5] != "Genre" ||
            fields[6] != "Format") throw ParsingError("Mismatched field names in header");
        
        while(getline(file, line)){
            line_number++;
            fields = split(line, ',');

            try{
                stoi(fields[0]);
            }catch(invalid_argument& e){
                throw ParsingError("Invalid format for ID");
            }catch(out_of_range& e){
                throw ParsingError("Ouf of range");
            }

            try{
                stof(fields[4]);
            }catch(invalid_argument& e){
                throw ParsingError("Invalid format for duration");
            }catch(out_of_range& e){
                throw ParsingError("Ouf of range");
            }

            if(fields[1].empty()) throw ParsingError("Title field can't be empty");
            if(fields[2].empty()) throw ParsingError("Artist field can't be empty");
            if(fields[3].empty()) throw ParsingError("Album field can't be empty");
            if(fields[5].empty()) throw ParsingError("Genre field can't be empty");
            if(fields[6].empty()) throw ParsingError("Format field can't be empty");
        }
    }catch(ParsingError& e){
        cerr << "Failed file format validation on line " + to_string(line_number) << ": " << e.what() << endl;
        file.close();
        return false;
    }
    file.close();
    return true;
}
