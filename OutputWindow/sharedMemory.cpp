#include "sharedMemory.h"

int OpenSharedMemory(HANDLE *hMapFile, unsigned char **sharedBuffer, int bufferSize, std::string bufferName)
{
	*hMapFile = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, bufferName.c_str());
	if (!*hMapFile)
		return 0;
	const int mapped = MapSharedMemory(hMapFile, sharedBuffer, bufferSize);
	return mapped ? 2 | mapped : 0;
}

void CloseSharedMemory(HANDLE *hMapFile, unsigned char **sharedBuffer)
{
	if(*sharedBuffer)
		UnmapViewOfFile(*sharedBuffer);
	*sharedBuffer = nullptr;
	if(*hMapFile)
		CloseHandle(*hMapFile);
	*hMapFile = nullptr;
}

int MapSharedMemory(HANDLE *hMapFile, unsigned char **sharedBuffer, int bufferSize)
{
	*sharedBuffer = (unsigned char*)MapViewOfFile(*hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, bufferSize);
	if(*sharedBuffer == NULL)
    {
		MessageBox(0, "Could not map shared memory", "Error", MB_OK);
		CloseHandle(*hMapFile);
		*hMapFile = nullptr;
        return 0;
	}
	return 4;
}

bool CreateExtraMemory(HANDLE *bufferHandle, DWORD *bufferLocation)
{
	*bufferHandle = HeapCreate(HEAP_CREATE_ENABLE_EXECUTE, 1024, 1024);
	*bufferLocation = (DWORD)HeapAlloc(*bufferHandle, HEAP_ZERO_MEMORY, 1024);

	if(*bufferHandle == 0)
        return false;
	return true;
}

void CloseExtraMemory(HANDLE *bufferHandle, DWORD *bufferLocation)
{
	if(*bufferHandle)
		HeapFree(*bufferHandle, 0, bufferLocation);
	*bufferHandle = nullptr; 
	*bufferLocation = 0;
}
