#include "stdafx/stdafx.hpp"
#include "descompressor/descompressor.hpp"

int __stdcall main( )
{
    const auto descompressor_ = std::make_unique<descompressor::c_descompressor>( );

    std::cout << "[+] verify module archieve: ";
    std::cin >> descompressor_->archieve_to_decompressor;

    auto archieve = descompressor_->read_file( descompressor_->archieve_to_decompressor );

    if ( archieve.size( ) >= 3 && archieve[ 0 ] == 'M' && archieve[ 1 ] == 'A' && archieve[ 2 ] == 'M' )
        archieve = descompressor_->decompress_archieve( archieve );

    auto list = descompressor_->read_archieve_decompressed( archieve );

    for ( auto& output_list : list )
        std::cout << output_list << std::endl;

    system( "pause" );

    std::cin.get( );
    return EXIT_SUCCESS;
}