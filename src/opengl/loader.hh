#pragma once

#include "stdint.h"


// #define GLEXT extern // Function pointers will be provided

#ifndef GL_LINKSCOPE
#define GL_LINKSCOPE extern
#endif

// #define GL_LINKSCOPE extern

// #ifdef GL_LOADER
//     #define GL_LINKSCOPE
// #else
//     #define GL_LINKSCOPE extern
// #endif

// #ifndef GL_LINKSCOPE
//     #define GL_LINKSCOPE extern // Function pointers will be provided
// #endif
// #ifdef GL_LOADER
//     #define GLEXT static
// #else
//     #define GLEXT extern
// #endif

// Constant values:
// https://registry.khronos.org/OpenGL/index_gl.php: "The OpenGL registry ... includes the XML API registry of reserved enumerants and functions"
// Below is a link to the up to date values that I use to populate this header file
// https://raw.githubusercontent.com/KhronosGroup/OpenGL-Registry/refs/heads/main/xml/gl.xml

#define GL_VERSION 0x1F02

#define GL_NO_ERROR 0
#define GL_INVALID_ENUM 0x0500
#define GL_INVALID_VALUE  0x0501
#define GL_INVALID_OPERATION 0x0502
#define GL_INVALID_FRAMEBUFFER_OPERATION 0x0506
#define GL_OUT_OF_MEMORY 0x0505
#define GL_STACK_UNDERFLOW 0x0504
#define GL_STACK_OVERFLOW 0x0503

#define GL_LINES 0x0001

#define GL_LINE 0x1B01
#define GL_FILL 0x1B02
#define GL_FRONT_AND_BACK 0x0408

#define GL_FALSE 0
#define GL_TRUE 1

#define GL_BYTE 0x1400
#define GL_UNSIGNED_BYTE 0x1401
#define GL_INT 0x1404
#define GL_UNSIGNED_INT 0x1405
#define GL_FLOAT 0x1406

#define GL_RGBA 0x1908

#define GL_TEXTURE0 0x84C0

#define GL_TEXTURE_1D 0x0DE0
#define GL_TEXTURE_2D 0x0DE1

#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_REPEAT 0x2901
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_NEAREST 0x2600
#define GL_LINEAR 0x2601
#define GL_TEXTURE_MAG_FILTER 0x2800
#define GL_TEXTURE_MIN_FILTER 0x2801

#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84


#define GL_ARRAY_BUFFER                 0x8892      ///     Vertex attributes
#define GL_ATOMIC_COUNTER_BUFFER        0x90ED      /// 	Atomic counter storage
#define GL_COPY_READ_BUFFER             0x8F36      /// 	Buffer copy source
#define GL_COPY_WRITE_BUFFER            0x8F37      /// 	Buffer copy destination
#define GL_DISPATCH_INDIRECT_BUFFER     0x90EE      /// 	Indirect compute dispatch commands
#define GL_DRAW_INDIRECT_BUFFER         0x8F3F      /// 	Indirect command arguments
#define GL_ELEMENT_ARRAY_BUFFER         0x8893      /// 	Vertex array indices
#define GL_PIXEL_PACK_BUFFER            0x88EB      /// 	Pixel read target
#define GL_PIXEL_UNPACK_BUFFER          0x88EC      /// 	Texture data source
#define GL_QUERY_BUFFER                 0x9192      /// 	Query result buffer
#define GL_SHADER_STORAGE_BUFFER        0x90D2      /// 	Read-write storage for shaders
#define GL_TEXTURE_BUFFER               0x8C2A      /// 	Texture data buffer
#define GL_TRANSFORM_FEEDBACK_BUFFER    0x8C8E      /// 	Transform feedback buffer
#define GL_UNIFORM_BUFFER               0x8A11      /// 	Uniform block storage

#define GL_STREAM_DRAW 0x88E0   /// The data store contents will be modified once and used at most a few times. The data store contents are modified by the application, and used as the source for GL drawing and image specification commands.
#define GL_STREAM_READ 0x88E1   /// The data store contents will be modified once and used at most a few times. The data store contents are modified by reading data from the GL, and used to return that data when queried by the application.
#define GL_STREAM_COPY 0x88E2   /// The data store contents will be modified once and used at most a few times. The data store contents are modified by reading data from the GL, and used as the source for GL drawing and image specification commands.
#define GL_STATIC_DRAW 0x88E4   /// The data store contents will be modified once and used many times. The data store contents are modified by the application, and used as the source for GL drawing and image specification commands.
#define GL_STATIC_READ 0x88E5   /// The data store contents will be modified once and used many times. The data store contents are modified by reading data from the GL, and used to return that data when queried by the application.
#define GL_STATIC_COPY 0x88E6   /// The data store contents will be modified once and used many times. The data store contents are modified by reading data from the GL, and used as the source for GL drawing and image specification commands.
#define GL_DYNAMIC_DRAW 0x88E8  /// The data store contents will be modified repeatedly and used many times. The data store contents are modified by the application, and used as the source for GL drawing and image specification commands.
#define GL_DYNAMIC_READ 0x88E9  /// The data store contents will be modified repeatedly and used many times. The data store contents are modified by reading data from the GL, and used to return that data when queried by the application.
#define GL_DYNAMIC_COPY 0x88EA  /// The data store contents will be modified repeatedly and used many times. The data store contents are modified by reading data from the GL, and used as the source for GL drawing and image specification commands.

#define GL_COLOR_BUFFER_BIT 0x00004000
#define GL_TRIANGLES 0x0004

#define GL_SRC_ALPHA 0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_DST_ALPHA 0x0304
#define GL_ONE_MINUS_DST_ALPHA 0x0305
#define GL_BLEND 0x0BE2

typedef signed long int     khronos_ssize_t; // TODO: IMPORT ALL TYPES FROM 'extern/glad/KHR/khrplatform.h'
typedef signed   long  int     khronos_intptr_t;
typedef khronos_ssize_t     GLsizeiptr;
typedef khronos_intptr_t     GLintptr;
// typedef signed long int*     GLintptr;


// https://wikis.khronos.org/opengl/OpenGL_Type

typedef uint32_t	GLenum;
typedef uint8_t	    GLboolean;
typedef uint32_t	GLbitfield;
typedef void		GLvoid;
typedef char	    GLchar;	
typedef int8_t	    GLbyte;	
typedef uint8_t	    GLubyte;
typedef int16_t		GLshort;
typedef uint16_t	GLushort;
typedef int32_t		GLint;	
typedef uint32_t	GLuint;	
typedef int32_t		GLsizei;
typedef float		GLfloat;





/**
    @brief short description explanation.
    @note Preconditions before calling. \n
    \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGenBuffers.xhtml

    \details Longer explanation. 
    asdf asdfghjk
 */
struct asdf; 

// https://registry.khronos.org/OpenGL-Refpages/gl4/


typedef void (*glGenBuffers_T)(GLsizei n, GLuint *buffers);
GL_LINKSCOPE glGenBuffers_T glGenBuffers; ///< @param n [GLsizei] Number of buffers  @param buffers [GLuint *] Array of buffer IDs @return void @brief [TLDR: generate buffer object names] \n glGenBuffers returns n buffer object names in buffers. There is no guarantee that the names form a contiguous set of integers; however, it is guaranteed that none of the returned names was in use immediately before the call to glGenBuffers. \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGenBuffers.xhtml @note Version > 2.0

typedef GLboolean (*glIsBuffer_T)(GLuint buffer);
GL_LINKSCOPE glIsBuffer_T glIsBuffer; ///< @param buffer [GLuint] Buffer ID to check @return is_buffer [GLboolean] true if the ID corresponds to a valid buffer @brief glIsBuffer returns GL_TRUE if buffer is currently the name of a buffer object. If buffer is zero, or is a non-zero value that is not currently the name of a buffer object, or if an error occurs, glIsBuffer returns GL_FALSE. A name returned by glGenBuffers, but not yet associated with a buffer object by calling glBindBuffer, is not the name of a buffer object. \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glIsBuffer.xhtml \n https://stackoverflow.com/questions/18193327/when-are-opengl-object-names-ever-zero-or-does-zero-ever-have-semantics @note Version > 2.0

typedef void (*glBindBuffer_T)(GLenum target, GLuint buffer);
GL_LINKSCOPE glBindBuffer_T glBindBuffer; ///< @param target [GLenum] Buffer Binding Target, e.g. GL_ARRAY_BUFFER or GL_ELEMENT_ARRAY_BUFFER  @param buffer [GLuint] buffer ID for which we specify the type @return [void] @brief glBindBuffer binds a buffer object to the specified buffer binding point. Calling glBindBuffer with target set to one of the accepted symbolic constants and buffer set to the name of a buffer object binds that buffer object name to the target. If no buffer object with name buffer exists, one is created with that name. When a buffer object is bound to a target, the previous binding for that target is automatically broken.  \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindBuffer.xhtml @note Version > 2.0

typedef void (*glBufferData_T)(GLenum target, GLsizeiptr size, const void *data, GLenum usage);
GL_LINKSCOPE glBufferData_T glBufferData; ///< @param target [GLenum] The target type for which the buffer is providing data @param size [GLsizeiptr] Specifies the size in bytes of the buffer object's new data store. @param data [] Specifies a pointer to data that will be copied into the data store for initialization, or NULL if no data is to be copied. @param usage [] Specifies the expected usage pattern of the data store. The symbolic constant must be GL_STREAM_DRAW, GL_STREAM_READ, GL_STREAM_COPY, GL_STATIC_DRAW, GL_STATIC_READ, GL_STATIC_COPY, GL_DYNAMIC_DRAW, GL_DYNAMIC_READ, or GL_DYNAMIC_COPY @return void  @brief glBufferData creates a new data store for a buffer object. The buffer object currently bound to target is used. \n While creating the new storage, any pre-existing data store is deleted. The new data store is created with the specified size in bytes and usage. If data is not NULL, the data store is initialized with data from this pointer. In its initial state, the new data store is not mapped, it has a NULL mapped pointer, and its mapped access is GL_READ_WRITE. usage is a hint to the GL implementation as to how a buffer object's data store will be accessed. This enables the GL implementation to make more intelligent decisions that may significantly impact buffer object performance. It does not, however, constrain the actual usage of the data store. usage can be broken down into two parts: first, the frequency of access (modification and usage), and second, the nature of that access. \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBufferData.xhtml @note Version > 2.0

typedef void (*glBufferSubData_T)(GLenum target, GLintptr offset, GLsizeiptr size, const void *data);
GL_LINKSCOPE glBufferSubData_T glBufferSubData; ///< @param target [GLenum] The target type for which the buffer is providing data @param offset [GLintptr]  Specifies the offset into the buffer object's data store where data replacement will begin, measured in bytes.   @param size [GLsizeiptr]  Specifies the size in bytes of the data store region being replaced.  @param data [] Specifies a pointer to data that will be copied into the data store for initialization, or NULL if no data is to be copied.  @return void  @brief glBufferSubData redefine some or all of the data store for the specified buffer object. Data starting at byte offset offset and extending for size bytes is copied to the data store from the memory pointed to by data. offset and size must define a range lying entirely within the buffer object's data store. \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBufferSubData.xhtml  @note Version > 2.0

typedef void (*glDeleteBuffers_T)(GLsizei n, const GLuint * buffers);
GL_LINKSCOPE glDeleteBuffers_T glDeleteBuffers; ///< @param n [GLsizei] Specifies the number of buffer objects to be deleted. @param buffers [const GLuint *] Specifies an array of buffer objects to be deleted.   @return void  @brief glDeleteBuffers deletes n buffer objects named by the elements of the array buffers. After a buffer object is deleted, it has no contents, and its name is free for reuse (for example by glGenBuffers). If a buffer object that is currently bound is deleted, the binding reverts to 0 (the absence of any buffer object). \n glDeleteBuffers silently ignores 0's and names that do not correspond to existing buffer objects.  \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDeleteBuffers.xhtml @note Version > 2.0



typedef void (*glGenVertexArrays_T)(GLsizei n, GLuint *arrays);
GL_LINKSCOPE glGenVertexArrays_T glGenVertexArrays; /// @brief Returns 'n' vertex array object names in 'arrays'. There is no guarantee that the names form a contiguous set of integers; however, it is guaranteed that none of the returned names was in use immediately before the call to glGenVertexArrays.  @param n [GLsizei] Specifies the number of vertex array object names to generate. @param arrays [GLuint*] Specifies an array in which the generated vertex array object names are stored. @return void>  @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGenVertexArrays.xhtml

typedef void (*glBindVertexArray_T)(GLuint array);
GL_LINKSCOPE glBindVertexArray_T glBindVertexArray; /// @brief Binds the vertex array object with name array. array is the name of a vertex array object previously returned from a call to glGenVertexArrays, or zero to break the existing vertex array object binding. If no vertex array object with name array exists, one is created when array is first bound. If the bind is successful no change is made to the state of the vertex array object, and any previous vertex array object binding is broken. @param array [GLuint] Specifies the name of the vertex array to bind. @return void  @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindVertexArray.xhtml

typedef void (*glDeleteVertexArrays_T)(GLsizei n, const GLuint *arrays);
GL_LINKSCOPE glDeleteVertexArrays_T glDeleteVertexArrays; /// @brief Deletes n vertex array objects whose names are stored in the array addressed by arrays. Once a vertex array object is deleted it has no contents and its name is again unused. If a vertex array object that is currently bound is deleted, the binding for that object reverts to zero and the default vertex array becomes current. Unused names in arrays are silently ignored, as is the value zero. @param n [GLsizei]  Specifies the number of vertex array objects to be deleted. @param arrays [const GLuint *]  Specifies the address of an array containing the n names of the objects to be deleted. @return void \n @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDeleteVertexArrays.xhtml

typedef void (*glVertexAttribPointer_T)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void * pointer);
GL_LINKSCOPE glVertexAttribPointer_T glVertexAttribPointer; /// @brief Specifies the location and data format of the array of generic vertex attributes at index index to use when rendering. size specifies the number of components per attribute and must be 1, 2, 3, 4, or GL_BGRA. type specifies the data type of each component, and stride specifies the byte stride from one attribute to the next, allowing vertices and attributes to be packed into a single array or stored in separate arrays. @param index [GLuint] Specifies the index of the generic vertex attribute to be modified. @param size [GLint] Specifies the number of components per generic vertex attribute. Must be 1, 2, 3, 4. Additionally, the symbolic constant GL_BGRA is accepted by glVertexAttribPointer. The initial value is 4. @param type [GLenum] Specifies the data type of each component in the array. The symbolic constants GL_BYTE, GL_INT, and GL_UNSIGNED_INT, etc. @param normalized [GLboolean] For glVertexAttribPointer, specifies whether fixed-point data values should be normalized (GL_TRUE) or converted directly as fixed-point values (GL_FALSE) when they are accessed. @param stride [GLsizei] Specifies the byte offset between consecutive generic vertex attributes. If stride is 0, the generic vertex attributes are understood to be tightly packed in the array. The initial value is 0. @param pointer [const void *] Specifies the offset of the first component of the first generic vertex attribute in the array in the data store of the buffer currently bound to the GL_ARRAY_BUFFER target. The initial value is 0. @return void  @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glVertexAttribPointer.xhtml

typedef void (*glVertexAttribIPointer_T)(GLuint index, GLint size, GLenum type, GLsizei stride, const void * pointer);
GL_LINKSCOPE glVertexAttribIPointer_T glVertexAttribIPointer;


typedef void (*glEnableVertexAttribArray_T)(GLuint index);
GL_LINKSCOPE glEnableVertexAttribArray_T glEnableVertexAttribArray; /// @brief Enables the generic vertex attribute array specified by index and uses currently bound vertex array object for the operation. @param index [GLuint] Specifies the index of the generic vertex attribute to be enabled or disabled. @return void @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glEnableVertexAttribArray.xhtml

typedef void (*glVertexAttribDivisor_T)(GLuint index, GLuint divisor);
GL_LINKSCOPE glVertexAttribDivisor_T glVertexAttribDivisor; /// @brief Enables the generic vertex attribute array specified by index and uses currently bound vertex array object for the operation. @param index [GLuint] Specifies the index of the generic vertex attribute to be enabled or disabled. @return void @see https://registry.khronos.org/OpenGL-Refpages/gl4/html/glEnableVertexAttribArray.xhtml


typedef GLuint (*glCreateProgram_T)(void);
GL_LINKSCOPE glCreateProgram_T glCreateProgram;

typedef GLuint (*glCreateShader_T)(GLenum shaderType);
GL_LINKSCOPE glCreateShader_T glCreateShader;

typedef void (*glShaderSource_T)(GLuint shader, GLsizei count, const char **string, const GLint *length);
GL_LINKSCOPE glShaderSource_T glShaderSource;

typedef void (*glCompileShader_T)(GLuint shader);
GL_LINKSCOPE glCompileShader_T glCompileShader;

typedef void (*glGetShaderiv_T)(GLuint shader, GLenum pname, GLint *params);
GL_LINKSCOPE glGetShaderiv_T glGetShaderiv;

typedef void (*glGetShaderInfoLog_T)(GLuint shader, GLsizei maxLength, GLsizei *length, GLchar *infoLog);
GL_LINKSCOPE glGetShaderInfoLog_T glGetShaderInfoLog;

typedef void (*glDeleteShader_T)(GLuint shader);
GL_LINKSCOPE glDeleteShader_T glDeleteShader;

typedef void (*glAttachShader_T)(GLuint program, GLuint shader);
GL_LINKSCOPE glAttachShader_T glAttachShader;

typedef void (*glLinkProgram_T)(GLuint program);
GL_LINKSCOPE glLinkProgram_T glLinkProgram;

typedef void (*glGetProgramiv_T)(GLuint program, GLenum pname, GLint *params);
GL_LINKSCOPE glGetProgramiv_T glGetProgramiv;

typedef void (*glGetProgramInfoLog_T)(GLuint program, GLsizei maxLength, GLsizei *length, GLchar *infoLog);
GL_LINKSCOPE glGetProgramInfoLog_T glGetProgramInfoLog;


typedef void (*glViewport_T)(GLint x, GLint y, GLsizei width, GLsizei height);
GL_LINKSCOPE glViewport_T glViewport;

typedef void (*glUseProgram_T)(GLuint program);
GL_LINKSCOPE glUseProgram_T glUseProgram;

typedef void (*glClearColor_T)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
GL_LINKSCOPE glClearColor_T glClearColor;

typedef void (*glClear_T)(GLbitfield mask);
GL_LINKSCOPE glClear_T glClear;

typedef void (*glDrawArrays_T)(GLenum mode, GLint first, GLsizei count);
GL_LINKSCOPE glDrawArrays_T glDrawArrays;

typedef void (*glDrawElements_T)(GLenum mode, GLsizei count, GLenum type, const void * indices);
GL_LINKSCOPE glDrawElements_T glDrawElements;

typedef void (*glDrawElementsInstanced_T)(GLenum mode, GLsizei count, GLenum type, const void * indices, GLsizei instancecount);
GL_LINKSCOPE glDrawElementsInstanced_T glDrawElementsInstanced;


typedef void (*glPolygonMode_T)(GLenum face, GLenum mode);
GL_LINKSCOPE glPolygonMode_T glPolygonMode;


typedef GLenum (*glGetError_T)(void);
GL_LINKSCOPE glGetError_T glGetError;

typedef GLubyte* (*glGetString_T)(GLenum val);
GL_LINKSCOPE glGetString_T glGetString;


typedef GLint (*glGetUniformLocation_T)(GLuint program, const GLchar *name);
GL_LINKSCOPE glGetUniformLocation_T glGetUniformLocation;

typedef void (*glUniform1f_T)(GLint location, GLfloat v0);
GL_LINKSCOPE glUniform1f_T glUniform1f;

typedef void (*glUniform2f_T)(GLint location, GLfloat v0, GLfloat v1);
GL_LINKSCOPE glUniform2f_T glUniform2f;

typedef void (*glUniformMatrix4fv_T)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
GL_LINKSCOPE glUniformMatrix4fv_T glUniformMatrix4fv;

typedef void (*glBlendFunc_T)(GLenum sfactor, GLenum dfactor);
GL_LINKSCOPE glBlendFunc_T glBlendFunc;

typedef void (*glEnable_T)(GLenum cap);
GL_LINKSCOPE glEnable_T glEnable;


typedef void (*glGenTextures_T)(GLsizei n, GLuint * textures);
GL_LINKSCOPE glGenTextures_T glGenTextures;

typedef void (*glBindTexture_T)(GLenum target, GLuint texture);
GL_LINKSCOPE glBindTexture_T glBindTexture;

typedef void (*glTexParameteri_T)(GLenum target, GLenum pname, GLint param);
GL_LINKSCOPE glTexParameteri_T glTexParameteri;

typedef void (*glTexImage2D_T)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void * data);
GL_LINKSCOPE glTexImage2D_T glTexImage2D;

typedef void (*glGenerateMipmap_T)(GLenum target);
GL_LINKSCOPE glGenerateMipmap_T glGenerateMipmap;

typedef void (*glActiveTexture_T)(GLenum texture);
GL_LINKSCOPE glActiveTexture_T glActiveTexture;



typedef void* (*voidptr_return_function)();
typedef void* (*getProcAddress_T)(const char* procedure_name);

void load_opengl(getProcAddress_T getProcAddress);