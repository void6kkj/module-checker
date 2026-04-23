#include "stdafx/stdafx.hpp"
#include "descompressor/descompressor.hpp"

namespace descompressor
{
    auto c_descompressor::decompress_archieve( const std::vector<char>& data ) -> std::vector<char>
    {
        if ( data.size( ) < 16 )
            return {};

        ULONG decompressed_size = *( ULONG* ) &data[ 4 ];
        const BYTE* compressed = ( BYTE* ) data.data( ) + 8;
        ULONG compressed_size = data.size( ) - 8;

        ULONG workspace_size = 0 , frag_size = 0;
        ULONG final_size = 0;

        std::vector<char> output( decompressed_size );

        USHORT formats[ ] = { 0x0004, 0x0003 };

        for ( USHORT format : formats )
        {
            if ( descompressor::RtlGetCompressionWorkSpaceSize( format , &workspace_size , &frag_size ) != 0 )
                continue;

            std::vector<char> workspace( workspace_size );

            NTSTATUS status = descompressor::RtlDecompressBufferEx( format , ( PUCHAR ) output.data( ) , decompressed_size , ( PUCHAR ) compressed , compressed_size , &final_size , workspace.data( ) );

            if ( status == 0 )
            {
                output.resize( final_size );
                return output;
            }
        }

        return {};
    }

    auto c_descompressor::read_file( const std::string& input ) -> std::vector<char>
    {
        std::string path = input;

        if ( input.find( ':' ) == std::string::npos && input.find( '\\' ) == std::string::npos )
        {
            char winDir[ MAX_PATH ] {};
            GetWindowsDirectoryA( winDir , MAX_PATH );

            std::string prefetchDir = std::string( winDir ) + "\\Prefetch\\";

            namespace fs = std::filesystem;

            std::string target = input;
            std::vector<std::string> matches;

            for ( const auto& entry : fs::directory_iterator( prefetchDir ) )
            {
                auto name = entry.path( ).filename( ).string( );

                if ( name.find( target ) != std::string::npos && name.ends_with( ".pf" ) )
                {
                    path = entry.path( ).string( );
                    break;
                }
            }
        }

        std::ifstream file( path , std::ios::binary );
        if ( !file.is_open( ) )
            return {};

        return std::vector<char>( ( std::istreambuf_iterator<char>( file ) ) , std::istreambuf_iterator<char>( ) );
    }

    auto c_descompressor::read_archieve_decompressed( const std::vector<char>& buffer ) -> std::vector<std::string>
    {
        std::vector<std::string> results;

        for ( size_t i = 0; i + 1 < buffer.size( ); i++ )
        {
            std::string current;
            size_t j = i;

            while ( j + 1 < buffer.size( ) )
            {
                wchar_t ch = buffer[ j ] | ( buffer[ j + 1 ] << 8 );

                if ( ch >= 32 && ch < 127 )
                {
                    current += ( char ) ch;
                    j += 2;
                }
                else
                    break;
            }

            if ( current.length( ) > 10 )
            {
                std::string lower = current;
                std::transform( lower.begin( ) , lower.end( ) , lower.begin( ) , ::tolower );

                bool list_modules = lower.find( ".dll" ) != std::string::npos || lower.find( ".exe" ) != std::string::npos;
                bool path_separator = lower.find( "\\" ) != std::string::npos;
                bool prefix_garbage = current[ 0 ] == '*' || current[ 0 ] == '(' || isdigit( ( unsigned char ) current[ 0 ] );

                if ( list_modules && path_separator && !prefix_garbage )
                    results.push_back( current );
            }

            i = j;
        }

        return results;
    }
}