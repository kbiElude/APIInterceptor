/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "capture/api_dump_loader/api_info.h"
#include "common/macros.h"
#include "replay_coverage.h"

Replay::ReplayEngineDLL::ReplayCoverage::ReplayCoverage(const ApiObjectUseFunc& in_api_object_use_func,
                                                        const SupportFunc&      in_support_func)
    :m_api_object_use_func(in_api_object_use_func),
     m_n_calls            (0),
     m_n_frames           (0),
     m_support_func       (in_support_func)
{
    /* Stub */
}

void Replay::ReplayEngineDLL::ReplayCoverage::add_segment(const Capture::APIDumpLoader::Workload& in_segment)
{
    if (in_segment.pointer_n_bytes != 0)
    {
        m_report.pointer_n_bytes = in_segment.pointer_n_bytes;
    }

    for (const auto& call : *in_segment.dumped_api_call_vec_ptr)
    {
        const CallSupport support = m_support_func(call.func);

        if (support != CallSupport::REPLAYED)
        {
            auto entry_iterator = m_function_entry_map.find(call.func);

            if (entry_iterator == m_function_entry_map.end() )
            {
                FunctionEntry entry;

                entry.first_call_index  = m_n_calls;
                entry.first_frame_index = m_n_frames;
                entry.function          = call.func;
                entry.support           = support;

                entry_iterator = m_function_entry_map.emplace(call.func,
                                                              entry).first;
            }

            entry_iterator->second.n_calls++;
        }

        for (const auto* argument_vec_ptr : {&call.arg_in_vec, &call.arg_out_vec})
        {
            for (const auto& argument : *argument_vec_ptr)
            {
                if (argument.type != APIInterceptor::ARGTYPE_DATA_CHUNK_ID)
                {
                    continue;
                }

                const bool is_chunk_present = (Capture::APIDumpLoader::get_data_chunk_ptr(in_segment,
                                                                                          argument.get_data_chunk_id() ) != nullptr);

                if (is_chunk_present)
                {
                    continue;
                }

                if (m_report.n_missing_chunk_references == 0)
                {
                    m_report.first_missing_chunk_call_index  = m_n_calls;
                    m_report.first_missing_chunk_frame_index = m_n_frames;
                    m_report.first_missing_chunk_function    = call.func;
                }

                m_report.n_missing_chunk_references++;
            }
        }

        {
            const D3DApiObjectUse api_object_use = m_api_object_use_func(call.func);

            track_api_object(api_object_use,
                             call);
        }

        m_n_calls++;

        if (Capture::APIDumpLoader::is_frame_boundary(call) )
        {
            m_n_frames++;
        }
    }
}

Replay::ReplayEngineDLL::ReplayCoverage::Report Replay::ReplayEngineDLL::ReplayCoverage::get_report() const
{
    Report result = m_report;

    result.n_calls  = m_n_calls;
    result.n_frames = m_n_frames;

    for (const auto& entry_pair : m_function_entry_map)
    {
        result.function_entry_vec.push_back(entry_pair.second);

        if (entry_pair.second.support == CallSupport::UNSUPPORTED)
        {
            result.n_unsupported_calls += entry_pair.second.n_calls;
        }
        else
        {
            result.n_skipped_calls += entry_pair.second.n_calls;
        }
    }

    return result;
}

bool Replay::ReplayEngineDLL::ReplayCoverage::is_replayable(const Report& in_report)
{
    return (in_report.n_foreign_device_creations == 0 &&
            in_report.n_missing_chunk_references == 0 &&
            in_report.n_unsupported_calls        == 0);
}

void Replay::ReplayEngineDLL::ReplayCoverage::track_api_object(const D3DApiObjectUse&                       in_api_object_use,
                                                                const Capture::APIDumpLoader::DumpedAPICall& in_call)
{
    const auto is_foreign_func = [this, &in_call]()
    {
        return (m_api_object_set.count(in_call.arg_in_vec.at(0).get_ptr_as_u64() ) == 0);
    };

    switch (in_api_object_use)
    {
        case D3DApiObjectUse::CREATES:
        {
            if (in_call.returned_value_ptr != nullptr)
            {
                m_api_object_set.insert(in_call.returned_value_ptr->get_ptr_as_u64() );
            }

            break;
        }

        case D3DApiObjectUse::CREATES_DEVICE:
        {
            if (is_foreign_func() )
            {
                if (m_report.n_foreign_device_creations == 0)
                {
                    m_report.first_foreign_device_call_index  = m_n_calls;
                    m_report.first_foreign_device_frame_index = m_n_frames;
                }

                m_report.n_foreign_device_creations++;
            }

            break;
        }

        case D3DApiObjectUse::HANDS_OUT:
        {
            for (const auto& argument : in_call.arg_out_vec)
            {
                if (argument.type == APIInterceptor::ARGTYPE_VOID_PTR)
                {
                    m_api_object_set.insert(argument.get_ptr_as_u64() );
                }
            }

            break;
        }

        case D3DApiObjectUse::NONE:
        {
            break;
        }

        case D3DApiObjectUse::QUERIES:
        {
            if (is_foreign_func() )
            {
                m_report.n_foreign_queries++;
            }

            break;
        }

        case D3DApiObjectUse::RELEASES:
        {
            if (Capture::APIDumpLoader::is_last_release(in_call) )
            {
                m_api_object_set.erase(in_call.arg_in_vec.at(0).get_ptr_as_u64() );
            }

            break;
        }

        default:
        {
            AI_FAIL_UNSUPPORTED(in_api_object_use);
        }
    }
}
