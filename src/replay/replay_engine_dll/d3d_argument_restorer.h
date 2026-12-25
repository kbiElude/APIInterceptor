/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The reverse of the argument capture of the hooks: turns the arguments that the dumper stored back into the arguments of the
 * call. A restorer is made for each argument of a method; its category (see hooks/common/types.h) tells what it does:
 *  - prepare() reads the dumped argument,
 *  - get() hands out the value to pass to the method,
 *  - finish() takes what the method wrote (an object, a handle) and registers it.
 *
 * The traits type of the API has:
 *   ArgumentCategoryOf<T>                            how an argument is captured
 *   StructTraits<S>                                  is_input_output of a structure
 *   fix_structure(S* inout_value, context_ptr)       changes a structure that the method reads and writes so that it makes sense in the replay
 *   read_structure(data_ptr, n_bytes, S* out_value)  reads such a structure as it was dumped
 */
#ifndef REPLAYENGINEDLL_D3D_ARGUMENT_RESTORER_H
#define REPLAYENGINEDLL_D3D_ARGUMENT_RESTORER_H

#include "common/api_function_argument.h"
#include "d3d_replay_context.h"
#include "interception/hooks/common/types.h"
#include "passive_restorer.h"
#include "win32_call_executor.h"
#include <string.h>
#include <string>
#include <type_traits>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        namespace D3DRestore
        {
            /* The restorers which have nothing to do after the call. */
            typedef ReplayEngineDLL::PassiveRestorer<D3DReplayContext> PassiveRestorer;

            template<typename Traits,
                     typename T,
                     Interception::Hooks::Common::ArgumentCategory category>
            class ArgumentRestorer;

            /* const S*: an input structure. */
            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::CONST_STRUCT> : public PassiveRestorer
            {
            public:
                ArgumentRestorer()
                    :m_value(nullptr)
                {
                    /* Stub */
                }

                T get() const
                {
                    return m_value;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    typedef typename Interception::Hooks::Common::PointeeOf<T>::type StructType;

                    const APIInterceptor::APIFunctionArgument* argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);
                    size_t                                     n_bytes      = 0;
                    const uint8_t*                             data_ptr     = in_context_ptr->get_chunk_data_ptr(argument_ptr,
                                                                                                                 &n_bytes);

                    (void) out_error_ptr;

                    m_value = (n_bytes >= sizeof(StructType) ) ? reinterpret_cast<T>(data_ptr)
                                                               : nullptr;

                    return true;
                }

            private:
                T m_value;
            };

            /* const GUID&. */
            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::GUID> : public PassiveRestorer
            {
            public:
                ArgumentRestorer()
                    :m_value()
                {
                    /* Stub */
                }

                const GUID& get() const
                {
                    return m_value;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    const APIInterceptor::APIFunctionArgument* argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);
                    size_t                                     n_bytes      = 0;
                    const uint8_t*                             data_ptr     = in_context_ptr->get_chunk_data_ptr(argument_ptr,
                                                                                                                &n_bytes);

                    (void) out_error_ptr;

                    if (n_bytes >= sizeof(GUID) )
                    {
                        ::memcpy(&m_value,
                                 data_ptr,
                                 sizeof(GUID) );
                    }

                    return true;
                }

            private:
                GUID m_value;
            };

            /* S*: a structure which the method writes (and, for a few, reads, too). */
            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::MUTABLE_STRUCT> : public PassiveRestorer
            {
            public:
                typedef typename Interception::Hooks::Common::PointeeOf<T>::type StructType;

                ArgumentRestorer()
                    :m_has_pointer(false),
                     m_value      ()
                {
                    /* Stub */
                }

                T get()
                {
                    return (m_has_pointer) ? &m_value
                                           : nullptr;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    const auto argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);

                    (void) out_error_ptr;

                    if (Traits::template StructTraits<StructType>::is_input_output)
                    {
                        size_t         n_bytes  = 0;
                        const uint8_t* data_ptr = in_context_ptr->get_chunk_data_ptr(argument_ptr,
                                                                                     &n_bytes);

                        m_has_pointer = Traits::read_structure(data_ptr,
                                                               n_bytes,
                                                              &m_value);

                        if (m_has_pointer)
                        {
                            Traits::fix_structure(&m_value,
                                                   in_context_ptr);
                        }
                    }
                    else
                    {
                        /* An output structure is dumped after the call; before it, there is just the pointer. */
                        m_has_pointer = (argument_ptr != nullptr);

                        if (m_has_pointer)
                        {
                            m_has_pointer = (argument_ptr->type != APIInterceptor::ARGTYPE_DATA_CHUNK_ID);
                        }

                        if (m_has_pointer)
                        {
                            m_has_pointer = (argument_ptr->get_ptr_as_u64() != 0);
                        }
                    }

                    return true;
                }

            private:
                bool       m_has_pointer;
                StructType m_value;
            };

            /* I*: an interface which the replay has created. */
            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::OBJECT> : public PassiveRestorer
            {
            public:
                ArgumentRestorer()
                    :m_value(nullptr)
                {
                    /* Stub */
                }

                T get() const
                {
                    return m_value;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    const auto argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);
                    void*      object_ptr   = nullptr;
                    bool       result       = false;

                    if (argument_ptr == nullptr)
                    {
                        *out_error_ptr = "A " + in_context_ptr->get_api_name() + " call has too few arguments.";

                        goto end;
                    }

                    if (in_context_ptr->get_live_object(*argument_ptr,
                                                       &object_ptr,
                                                        out_error_ptr) == false)
                    {
                        goto end;
                    }

                    m_value = static_cast<T>(object_ptr);
                    result  = true;

                end:
                    return result;
                }

            private:
                T m_value;
            };

            /* I** and void**: a pointer which the method writes, and which the replay registers. */
            template<typename Pointee>
            class OutPointerRestorer
            {
            public:
                OutPointerRestorer()
                    :m_has_pointer(false),
                     m_value      (nullptr)
                {
                    /* Stub */
                }

                void finish(D3DReplayContext* in_context_ptr,
                            const size_t&     in_n_argument,
                            const bool&       in_is_success)
                {
                    const auto out_argument_ptr = in_context_ptr->get_out_argument_ptr(in_n_argument);

                    if (in_is_success               &&
                        m_value          != nullptr &&
                        out_argument_ptr != nullptr)
                    {
                        in_context_ptr->register_object(out_argument_ptr->get_ptr_as_u64(),
                                                        m_value);
                    }
                }

                Pointee** get()
                {
                    return (m_has_pointer) ? &m_value
                                           : nullptr;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    const auto argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);

                    (void) out_error_ptr;

                    m_has_pointer = (argument_ptr != nullptr);

                    if (m_has_pointer)
                    {
                        m_has_pointer = (argument_ptr->get_ptr_as_u64() != 0);
                    }

                    /* A call may have given no object to the application, either (GetRenderTarget() for a target that is not set). */
                    if (m_has_pointer)
                    {
                        const auto out_argument_ptr = in_context_ptr->get_out_argument_ptr(in_n_argument);
                        const bool is_null_recorded = (out_argument_ptr                   != nullptr &&
                                                       out_argument_ptr->get_ptr_as_u64() == 0);

                        if (is_null_recorded == false)
                        {
                            in_context_ptr->expect_creation();
                        }
                    }

                    return true;
                }

            private:
                bool     m_has_pointer;
                Pointee* m_value;
            };

            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::OBJECT_OUT>
                : public OutPointerRestorer<typename Interception::Hooks::Common::PointeeOf<typename Interception::Hooks::Common::PointeeOf<T>::type>::type>
            {
                /* Stub */
            };

            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::POINTER_OUT> : public OutPointerRestorer<void>
            {
                /* Stub */
            };

            /* Integers, floats and enums. */
            template<typename T,
                     bool     is_number = (std::is_arithmetic<T>::value || std::is_enum<T>::value)>
            class ScalarRestorer : public PassiveRestorer
            {
            public:
                ScalarRestorer()
                    :m_value()
                {
                    /* Stub */
                }

                T get() const
                {
                    return m_value;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    typedef typename Interception::Hooks::Common::ScalarConversion<T>::type NumberType;

                    const auto argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);
                    NumberType number       = NumberType();
                    bool       result       = false;

                    if (argument_ptr == nullptr)
                    {
                        *out_error_ptr = "A " + in_context_ptr->get_api_name() + " call has too few arguments.";

                        goto end;
                    }

                    if (read_number(*argument_ptr,
                                   &number) == false)
                    {
                        *out_error_ptr = "A " + in_context_ptr->get_api_name() + " call has an argument of an unexpected kind.";

                        goto end;
                    }

                    /* Shader handles and state block tokens are DWORDs. */
                    if (std::is_integral<NumberType>::value)
                    {
                        number = static_cast<NumberType>(in_context_ptr->map_handle_argument(in_n_argument,
                                                                                             static_cast<uint32_t>(number) ));
                    }

                    m_value = static_cast<T>(number);
                    result  = true;

                end:
                    return result;
                }

            private:
                T m_value;
            };

            /* A pointer: the data the dumper stored apart from the arguments, if there is any. */
            template<typename T>
            class ScalarRestorer<T, false> : public PassiveRestorer
            {
            public:
                ScalarRestorer()
                    :m_value(nullptr)
                {
                    /* Stub */
                }

                T get() const
                {
                    return m_value;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    size_t n_bytes = 0;

                    (void) out_error_ptr;

                    m_value = reinterpret_cast<T>(const_cast<uint8_t*>(in_context_ptr->get_extra_data_ptr(in_n_argument,
                                                                                                          &n_bytes) ));

                    return true;
                }

            private:
                T m_value;
            };

            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::SCALAR> : public ScalarRestorer<T>
            {
                /* Stub */
            };

            /* A window of the replay. */
            template<typename Traits>
            class ArgumentRestorer<Traits, HWND, Interception::Hooks::Common::ArgumentCategory::SCALAR> : public PassiveRestorer
            {
            public:
                ArgumentRestorer()
                    :m_value(nullptr)
                {
                    /* Stub */
                }

                HWND get() const
                {
                    return m_value;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    const auto argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);
                    uint64_t   live_window  = 0;
                    bool       result       = false;

                    if (argument_ptr == nullptr)
                    {
                        *out_error_ptr = "A " + in_context_ptr->get_api_name() + " call has too few arguments.";

                        goto end;
                    }

                    if (in_context_ptr->get_live_handle(ObjectKind::HWND,
                                                       *argument_ptr,
                                                       &live_window) == false)
                    {
                        *out_error_ptr = "A window which the replay has not created is used.";

                        goto end;
                    }

                    m_value = reinterpret_cast<HWND>(live_window);
                    result  = true;

                    Win32CallExecutor::on_window_drawn_into(m_value);

                end:
                    return result;
                }

            private:
                HWND m_value;
            };

            /* BYTE**: where a lock gives out the memory. */
            template<typename Traits>
            class ArgumentRestorer<Traits, BYTE**, Interception::Hooks::Common::ArgumentCategory::SCALAR> : public PassiveRestorer
            {
            public:
                ArgumentRestorer()
                    :m_value(nullptr)
                {
                    /* Stub */
                }

                BYTE** get()
                {
                    return &m_value;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    (void) in_context_ptr;
                    (void) in_n_argument;
                    (void) out_error_ptr;

                    return true;
                }

            private:
                BYTE* m_value;
            };

            /* U*: an integer which the method writes; a handle which the method creates is registered. */
            template<typename Traits, typename T>
            class ArgumentRestorer<Traits, T, Interception::Hooks::Common::ArgumentCategory::SCALAR_OUT>
            {
            public:
                typedef typename Interception::Hooks::Common::PointeeOf<T>::type NumberType;

                ArgumentRestorer()
                    :m_has_pointer(false),
                     m_value      ()
                {
                    /* Stub */
                }

                void finish(D3DReplayContext* in_context_ptr,
                            const size_t&     in_n_argument,
                            const bool&       in_is_success)
                {
                    if (in_is_success &&
                        m_has_pointer)
                    {
                        in_context_ptr->register_handle(in_n_argument,
                                                        static_cast<uint32_t>(m_value) );
                    }
                }

                T get()
                {
                    return (m_has_pointer) ? &m_value
                                           : nullptr;
                }

                bool prepare(D3DReplayContext* in_context_ptr,
                             const size_t&     in_n_argument,
                             std::string*      out_error_ptr)
                {
                    const auto argument_ptr = in_context_ptr->get_in_argument_ptr(in_n_argument);

                    (void) out_error_ptr;

                    m_has_pointer = (argument_ptr != nullptr);

                    if (m_has_pointer)
                    {
                        m_has_pointer = (argument_ptr->get_ptr_as_u64() != 0);
                    }

                    return true;
                }

            private:
                bool       m_has_pointer;
                NumberType m_value;
            };
        }
    }
}

#endif /* REPLAYENGINEDLL_D3D_ARGUMENT_RESTORER_H */
