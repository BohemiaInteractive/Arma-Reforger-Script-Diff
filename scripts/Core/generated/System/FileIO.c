/*
===========================================
Do not modify, this script is generated
===========================================
*/

/*!
\addtogroup System
\{
*/

/*!
File access rules:
- Writing outside "$profile:" and "$logs:" requires user authorization.
- Reading outside "$profile:" and "$logs:" is allowed only for whitelisted resource
  extensions (e.g. .conf, .layout, .et), anything else requires user authorization.
- Reading and writing "$profile:.save/" requires user authorization.
- Absolute paths and paths containing ".." always require user authorization.
*/
sealed class FileIO
{
	private void FileIO();
	private void ~FileIO();

	[Obsolete("use FileIO.FileExists")] static bool FileExist(string name) { return FileExists(name); }

	/*!
	\param name Name of a file to open (you can use filesystem prefixes; for accessing profile dir use '$profile', e.g. '$profile:myFileName.txt')
	\param mode Constants FileMode.WRITE, FileMode.READ or FileMode.APPEND flag can be used
	\return file handle or null if fails
	*/
	static proto ref FileHandle OpenFile(string name, FileMode mode);
	//! Creates a parser for use with ParseHandle.ParseLine and ParseHandle.EndParse, null on failure.
	static proto ParseHandle BeginParse(string filename);
	static proto bool FileExists(string name);
	//! Makes a directory tree.
	static proto bool MakeDirectory(string name);
	static proto bool DeleteFile(string name);
	//! Copy file, destName is overwritten if it exists.
	static proto bool CopyFile(string sourceName, string destName);
	/*!
	\brief Find files with extension in given path on all FileSystems accessible for game

	Returns false only if access is denied or the callback is invalid.
	@code
		array<string> files = {};
		FileIO.FindFiles(files.Insert, "$profile:", ".txt");
		files.Debug();
	@endcode
	*/
	static proto bool FindFiles(FindFilesCallback callback, string path, string ext);
}

/*!
\}
*/
