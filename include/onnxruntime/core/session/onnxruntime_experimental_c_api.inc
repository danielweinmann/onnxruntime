// Copyright (c) Microsoft Corporation. All rights reserved.
// Licensed under the MIT License.

// Central declaration list for experimental C API functions.
//
// This file is included multiple times with different definitions of ORT_EXPERIMENTAL_API to generate constructs like
// typedefs, name constants, registration table entries, and C++ accessors.
//
// The X-macro (https://en.wikipedia.org/wiki/X_macro) ORT_EXPERIMENTAL_API has the following signature:
//   ORT_EXPERIMENTAL_API(SinceVersion, ReturnType, Name, Params...)
//
//     SinceVersion: The ORT API version in which the function was first introduced.
//                   Must be a numeric literal (e.g., 28), not a macro like ORT_API_VERSION.
//     ReturnType:   The return type of the function (typically OrtStatusPtr).
//     Name:         The base name (without version suffix). By convention, prefixed with the target stable struct
//                   (e.g., OrtApi_Foo for functions destined for OrtApi).
//     Params:       The parameter list, using SAL annotations as in other ORT C API declarations.
//
// The function lookup name is mechanically generated as Name_SinceV<SinceVersion>.
//
// Experimental function lifecycle rules:
//   - Adding: Add one ORT_EXPERIMENTAL_API line with the current API version and implement it.
//   - Removing: Delete the line. The versioned name is inherently unique and cannot be reused.
//   - Changing a signature: Add a new entry at the current API version (producing a new name) and optionally delete
//     the old entry. Both can coexist during a transition period.
//   - Promoting to stable: Move the function to the stable API struct (append-only, drop the _SinceV<SinceVersion>
//     suffix). Delete the experimental entry.

/** \brief Test-only experimental function that exercises the lookup mechanism end-to-end.
 *
 * This entry is kept permanently for regression coverage of the experimental API mechanism.
 *
 * \param[out] out The output of this function, the value 12345.
 *
 * \snippet{doc} snippets.dox OrtStatus Return Value
 */
ORT_EXPERIMENTAL_API(28, OrtStatusPtr, OrtApi_ExperimentalApiTest, _Out_ int64_t* out)

/** \brief Registers a callback to provide EPContext binary data during session load.
 *
 * When loading a compiled model with external (non-embedded) EPContext binary data, an execution provider can
 * retrieve this callback from OrtEpContextConfig and call it instead of reading the binary data from disk.
 *
 * Reading happens at session load, so this callback is configured on OrtSessionOptions. The corresponding write
 * callback runs only at compile time and is configured on OrtModelCompilationOptions via
 * OrtCompileApi_ModelCompilationOptions_SetEpContextDataWriteFunc.
 *
 * The state pointer is stored as-is and is not owned by ORT. It must remain valid while any session or EP created
 * from these options may call the callback. If the same state may be used by multiple EPs or threads, the application
 * is responsible for synchronization.
 *
 * \param[in] options The OrtSessionOptions instance.
 * \param[in] read_func The OrtReadNamedBufferFunc callback.
 * \param[in] state Opaque state passed to read_func. Can be NULL.
 *
 * \snippet{doc} snippets.dox OrtStatus Return Value
 */
ORT_EXPERIMENTAL_API(28, OrtStatusPtr, OrtApi_SessionOptions_SetEpContextDataReadFunc,
                     _Inout_ OrtSessionOptions* options, _In_ OrtReadNamedBufferFunc read_func, _In_opt_ void* state)

/** \brief Sets a callback for writing EPContext binary data during compilation.
 *
 * When EPContext embed mode is disabled, execution providers can retrieve this callback from OrtEpContextConfig and
 * call it instead of writing EPContext binary data directly to disk.
 *
 * Writing happens only at compile time, so this callback is configured on OrtModelCompilationOptions. The
 * corresponding read callback runs at session load and is configured on OrtSessionOptions via
 * OrtApi_SessionOptions_SetEpContextDataReadFunc.
 *
 * The state pointer is stored as-is and is not owned by ORT. It must remain valid for the duration of the compile
 * operation that may call the callback. If the same state may be used by multiple EPs or threads, the application is
 * responsible for synchronization.
 *
 * \param[in] model_compile_options The OrtModelCompilationOptions instance.
 * \param[in] write_func The OrtWriteNamedBufferFunc callback used to write EPContext bytes.
 * \param[in] state Opaque state passed to write_func. Can be NULL.
 *
 * \snippet{doc} snippets.dox OrtStatus Return Value
 */
ORT_EXPERIMENTAL_API(28, OrtStatusPtr, OrtCompileApi_ModelCompilationOptions_SetEpContextDataWriteFunc,
                     _In_ OrtModelCompilationOptions* model_compile_options, _In_ OrtWriteNamedBufferFunc write_func,
                     _In_opt_ void* state)

/** \brief Extracts the EPContext configuration (callbacks and state) from an OrtSessionOptions instance.
 *
 * The EP should call this during CreateEp() while session_options is still valid, and store the returned handle for
 * use during Compile(). The returned config is always non-NULL and must be released with
 * OrtEpApi_ReleaseEpContextConfig.
 *
 * The returned handle owns only ORT's copy of callback function pointers and opaque state pointer values. It does not
 * own the application-provided state. The application is responsible for keeping callback state valid and
 * synchronized while an EP may call callbacks retrieved from this config.
 *
 * \param[in] session_options The OrtSessionOptions instance.
 * \param[out] config The extracted OrtEpContextConfig.
 *
 * \snippet{doc} snippets.dox OrtStatus Return Value
 */
ORT_EXPERIMENTAL_API(28, OrtStatusPtr, OrtEpApi_SessionOptions_GetEpContextConfig,
                     _In_ const OrtSessionOptions* session_options, _Outptr_ OrtEpContextConfig** config)

/** \brief Release an OrtEpContextConfig instance.
 *
 * \param[in] config The OrtEpContextConfig instance to release. May be NULL.
 */
ORT_EXPERIMENTAL_API(28, void, OrtEpApi_ReleaseEpContextConfig, _Frees_ptr_opt_ OrtEpContextConfig* config)

/** \brief Get the application-provided EPContext data read callback.
 *
 * Returns the OrtReadNamedBufferFunc and opaque state pointer registered via
 * OrtApi_SessionOptions_SetEpContextDataReadFunc. If no callback was registered, *read_func and *state are set to
 * NULL. The EP is responsible for calling the callback when present and for using its own normal read path when no
 * callback is present.
 *
 * \param[in] config The OrtEpContextConfig from OrtEpApi_SessionOptions_GetEpContextConfig.
 * \param[out] read_func The registered read callback, or NULL if none was registered.
 * \param[out] state Opaque state pointer passed to read_func, or NULL if none was registered.
 *
 * \snippet{doc} snippets.dox OrtStatus Return Value
 */
ORT_EXPERIMENTAL_API(28, OrtStatusPtr, OrtEpApi_EpContextConfig_GetEpContextDataReadFunc,
                     _In_ const OrtEpContextConfig* config, _Out_ OrtReadNamedBufferFunc* read_func,
                     _Out_ void** state)

/** \brief Get the application-provided EPContext data write callback.
 *
 * Returns the OrtWriteNamedBufferFunc and opaque state pointer registered via
 * OrtCompileApi_ModelCompilationOptions_SetEpContextDataWriteFunc. If no callback was registered, *write_func and
 * *state are set to NULL. The EP is responsible for calling the callback when present and for using its own normal
 * write path when no callback is present.
 *
 * \param[in] config The OrtEpContextConfig from OrtEpApi_SessionOptions_GetEpContextConfig.
 * \param[out] write_func The registered write callback, or NULL if none was registered.
 * \param[out] state Opaque state pointer passed to write_func, or NULL if none was registered.
 *
 * \snippet{doc} snippets.dox OrtStatus Return Value
 */
ORT_EXPERIMENTAL_API(28, OrtStatusPtr, OrtEpApi_EpContextConfig_GetEpContextDataWriteFunc,
                     _In_ const OrtEpContextConfig* config, _Out_ OrtWriteNamedBufferFunc* write_func,
                     _Out_ void** state)
