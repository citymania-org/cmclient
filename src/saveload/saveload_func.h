/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file saveload_func.h Functions related to saving and loading games. */

#ifndef SAVELOAD_FUNC_H
#define SAVELOAD_FUNC_H

#include "saveload_type.h"
#include "saveload_filter.h"
#include "../core/label_type.hpp"
#include "../fileio_type.h"
#include "../fios.h"

/** Unique 4-letter tag for the different saveload formats. */
using SaveLoadFormatTag = Label<struct SaveLoadFormatLabelTag>;

namespace citymania {

enum class CompressionMethod : uint8_t {
	None = 0u,
	LZO = 1u,
	Zlib = 2u,
	ZSTD = 3u,
	LZMA = 4u,
};

/** The format for a reader/writer type of a savegame */
struct SaveLoadFormat {
	uint8_t id;                             ///< unique integer id of this savegame format (only used for networking so is not guaranteed to be preserved between versions)
	std::string_view name; ///< name of the compressor/decompressor (debug-only)
	SaveLoadFormatTag tag;                  ///< the 4-letter tag by which it is identified in the savegame

	std::shared_ptr<LoadFilter> (*init_load)(std::shared_ptr<LoadFilter> chain); ///< Constructor for the load filter.
	std::shared_ptr<SaveFilter> (*init_write)(std::shared_ptr<SaveFilter> chain, uint8_t compression); ///< Constructor for the save filter.

	CompressionMethod method;               ///< compression method used in this format
	uint8_t min_compression;                ///< the minimum compression level of this format
	uint8_t default_compression;            ///< the default compression level of this format
	uint8_t max_compression;                ///< the maximum compression level of this format
};

/** The preset to use for generating savegames */
struct SavePreset {
	const SaveLoadFormat *format;  ///< savegame format to use
	uint8_t compression_level;     ///< compression level to use
};

std::optional<SavePreset> FindCompatibleSavePreset(const std::string &server_formats, uint8_t client_format_flags);
uint8_t GetAvailableLoadFormats();

} // namespace citymania

/** Deals with the type of the savegame, independent of extension */
struct FileToSaveLoad {
	SaveLoadOperation file_op;       ///< File operation to perform.
	FiosType ftype;                  ///< File type.
	std::string name;                ///< Name of the file.
	EncodedString title;             ///< Internal name of the game.

	void SetMode(const FiosType &ft, SaveLoadOperation fop = SaveLoadOperation::Load);
	void Set(const FiosItem &item);
};

extern FileToSaveLoad _file_to_saveload;

std::string GenerateDefaultSaveName();
EncodedString GetSaveLoadErrorType();
EncodedString GetSaveLoadErrorMessage();
SaveLoadResult SaveOrLoad(std::string_view filename, SaveLoadOperation fop, DetailedFileType dft, Subdirectory sb, bool threaded = true);
void WaitTillSaved();
void ProcessAsyncSaveFinish();
void DoExitSave();

void DoAutoOrNetsave(FiosNumberedSaveName &counter);

SaveLoadResult SaveWithFilter(std::shared_ptr<struct SaveFilter> writer, bool threaded, citymania::SavePreset preset);
SaveLoadResult LoadWithFilter(std::shared_ptr<struct LoadFilter> reader);

bool SaveloadCrashWithMissingNewGRFs();

extern std::string _savegame_format;
extern bool _do_autosave;

#endif /* SAVELOAD_FUNC_H */
