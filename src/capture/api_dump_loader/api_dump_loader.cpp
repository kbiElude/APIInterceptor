/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * A workload file is a header, followed by a sequence of segments (one per spill of the dumper's memory to disk). Data
 * chunk IDs count across segments. See common/workload_format.h for the layout.
 */
#include "capture/api_dump_loader/api_dump_loader.h"

const Capture::APIDumpLoader::DataChunk* Capture::APIDumpLoader::get_data_chunk_ptr(const Workload& in_workload,
                                                                                    const uint32_t& in_data_chunk_id)
{
    const DataChunk* result = nullptr;

    if (in_data_chunk_id                                    >= in_workload.first_data_chunk_id &&
        in_data_chunk_id - in_workload.first_data_chunk_id  <  in_workload.data_chunk_ptr_vec.size() )
    {
        result = in_workload.data_chunk_ptr_vec.at(in_data_chunk_id - in_workload.first_data_chunk_id).get();
    }

    return result;
}
