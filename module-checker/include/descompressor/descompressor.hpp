#pragma once

#include "stdafx/stdafx.hpp"

namespace descompressor
{
	extern "C" NTSTATUS NTAPI RtlGetCompressionWorkSpaceSize( USHORT CompressionFormatAndEngine , PULONG CompressBufferWorkSpaceSize , PULONG CompressFragmentWorkSpaceSize );
	extern "C" NTSTATUS NTAPI RtlDecompressBufferEx( USHORT CompressionFormat , PUCHAR UncompressedBuffer , ULONG UncompressedBufferSize , PUCHAR CompressedBuffer , ULONG CompressedBufferSize , PULONG FinalUncompressedSize , PVOID WorkSpace );

	class c_descompressor
	{
	public:
		c_descompressor( ) = default;
		~c_descompressor( ) = default;

		auto decompress_archieve( const std::vector<char>& data ) -> std::vector<char>;
		auto read_file( const std::string& path ) -> std::vector<char>;
		auto read_archieve_decompressed( const std::vector<char>& buffer ) -> std::vector<std::string>;

		std::string archieve_to_decompressor {};
	};
}