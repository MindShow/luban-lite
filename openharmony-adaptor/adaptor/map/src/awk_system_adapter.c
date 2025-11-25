#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rtthread.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <awk.h>
#include <awk_adapter.h>
#include "awk_system_adapter.h"
#include <dfs_file.h>
#include <dfs_private.h>
#include <sys/errno.h>
#include <dfs_private.h>
#include <rthw.h>
#include <string.h>
#define CONFIG_AWK_MEM_POOL_SIZE (1024 * 1024)
#define CONFIG_AWK_FAST_MEM_POOL_SIZE (2 * 1024 * 1024)

//内存适配
static __attribute__((aligned(8))) char awk_heap_mem[CONFIG_AWK_MEM_POOL_SIZE];
static struct rt_memheap awk_heap;

static __attribute__((aligned(8))) char awk_fast_heap_mem[CONFIG_AWK_FAST_MEM_POOL_SIZE];
static struct rt_memheap awk_fast_heap;

//内存堆初始化
static int awk_heap_init(void)
{
    rt_memheap_init(&awk_heap,"awk_heap",awk_heap_mem,CONFIG_AWK_MEM_POOL_SIZE);
    rt_memheap_init(&awk_fast_heap,"awk_fast_heap",awk_fast_heap_mem,CONFIG_AWK_FAST_MEM_POOL_SIZE);
    return 0;
}

//注册为系统初始化函数，确保在系统启动阶段执行
INIT_BOARD_EXPORT(awk_heap_init);

void *get_awk_fast_heap(void)
{
    return awk_fast_heap.start_addr;
}

//static struct rt_spinlock awk_heap_lock;

void* awk_fast_mem_malloc_adapter(size_t size, int type)
{
    void *ptr;
//	rt_spin_lock(&awk_heap_lock);
	ptr = rt_memheap_alloc(&awk_fast_heap, size);
//	rt_spin_unlock(&awk_heap_lock);
    return ptr;
}

void awk_fast_mem_free_adapter(void* ptr)
{
//    rt_spin_lock(&awk_heap_lock);
    rt_memheap_free(ptr);
//    rt_spin_unlock(&awk_heap_lock);
}
/**
 * @brief 分配内存时回调，参考malloc
 * @return {*}
 */    
 void* awk_mem_malloc_adapter(size_t size) 
{
	void *ptr;
//	rt_spin_lock(&awk_heap_lock);
	ptr = rt_memheap_alloc(&awk_heap, size);
//	rt_spin_unlock(&awk_heap_lock);
	return ptr;
}
/**
 * @brief 释放内存时回调，参考free
 * @param {void*} ptr
 * @return {*}
 */
void awk_mem_free_adapter(void* ptr) 
{
//    rt_spin_lock(&awk_heap_lock);
    rt_memheap_free(ptr);
//    rt_spin_unlock(&awk_heap_lock);
}
/**
 * @brief 分配内存的回调，参考calloc
 * @return {*}
 */
void* awk_mem_calloc_adapter(size_t count, size_t size) 
{
    void *ptr;
    size_t wanted_size;
//    rt_spin_lock(&awk_heap_lock);
    wanted_size = count * size;
    ptr = rt_memheap_alloc(&awk_heap, wanted_size);
    if (ptr != NULL) {
		memset(ptr, 0, wanted_size);
	}
//    rt_spin_unlock(&awk_heap_lock);
    return ptr;
}
/**
 * @brief 重新分配内存的回调，参考realloc
 * @return {*}
 */  
void* awk_mem_realloc_adapter(void* ptr, size_t size) 
{
    void *new_ptr;
//    rt_spin_lock(&awk_heap_lock);
    new_ptr = rt_memheap_realloc(&awk_heap, ptr, size);
//    rt_spin_unlock(&awk_heap_lock);
    return new_ptr;
}

//文件适配
#include <dfs.h>

/**
* @brief 打开文件的回调,参考fopen
* @return {*}
*/
void* awk_file_open_adapter(const char *filename, const char *mode)
{
    int rc = 0;
    struct dfs_fd *fd;
    int flags = 0;
    fd = awk_mem_malloc_adapter(sizeof(struct dfs_fd));
    memset(fd, 0, sizeof(struct dfs_fd));
    if(fd == NULL)
    {
        printf("fd null\n");
        return NULL;
    }
    for(int i = 0; i<strlen(mode); i++)
    {
        switch(mode[i])
        {
            case 'r':
                if(awk_file_exists_adapter(filename) == false)
                    goto err_handle;
                flags |= O_RDONLY;
                break;
            case 'w':
                flags |= O_WRONLY | O_CREAT;
                if(awk_file_exists_adapter(filename) == true)
                break;
            case '+':
                flags |= O_RDWR;
                break;
            default:
                break;
        }
    }
    rc = dfs_file_open(fd, filename, flags);
    if(rc < 0)
    {
        goto err_handle;
    }
    return (void *)fd;
err_handle:
    awk_mem_free_adapter(fd);
    return NULL;
}
/**
* @brief 关闭文件的回调，参考fclose
* @param {void*} handler
* @return {*}
*/
int awk_file_close_adapter(void* handler)
{
    struct dfs_fd *fd = (struct dfs_fd*)handler;
    int rc = 0;
    if(fd)
    {
        rc = dfs_file_close(fd);
        awk_mem_free_adapter(fd);
    }
    return rc;
}
/**
* @brief 读文件的回调，参考fread
* @param {void} *ptr buffer
* @param {size_t} size 大小
* @param {size_t} nmembs 块数量
* @param {void*} handler 文件指针
* @return {*}
*/
size_t awk_file_read_adapter(void *ptr, size_t size, void* handler)
{
    struct dfs_fd *fd = (struct dfs_fd*)handler;
    int rc = 0;
    if(fd == NULL)
    {
        printf("awk_file_read_adapter failed, handler null!\n");
        return -1;
    }
    rc = dfs_file_read(fd, ptr, size);
    if(rc != size)
    {
        printf("awk_file_read_adapter failed, rc:%d, size %ld\n", rc, size);
    }
    return rc;
}
/**
* @brief 写文件时回调，参考fwrite
* @param {void} *ptr buffer
* @param {size_t} size 大小
* @param {size_t} nmembs 块数量
* @param {void*} handler 文件指针
* @return {*}
*/
size_t awk_file_write_adapter(void *ptr, size_t size, void* handler)
{
    struct dfs_fd *fd = (struct dfs_fd*)handler;
    int rc = 0;
    if(fd == NULL)
    {
        printf("awk_file_write_adapter failed, handler null!\n");
        return -1;
    }
    rc = dfs_file_write(fd, ptr, size);
    if (rc != size) {
		printf("awk_file_write_adapter failed, rc:%d, size %ld\n", rc, size);
	}
    return rc;
}
/**
* @brief 参考fseek
* @param {void} *handler 文件指针
* @param {long} offset 偏移
* @param {int} where 位置
* @return {*}
*/
int awk_file_seek_adapter(void *handler, long offset, int where)
{
    struct dfs_fd *d = (struct dfs_fd*)handler;
    int result;
    if (d == NULL)
    {
        rt_set_errno(-EBADF);
        return -1;
    }
    switch (where)
    {
        case SEEK_SET:
            break;
        case SEEK_CUR:
            offset += d->pos;
            break;
        case SEEK_END:
            offset += d->size;
            break;
        default:
            fd_put(d);
            rt_set_errno(-EINVAL);
            return -1;
    }
    if (offset < 0)
    {
        fd_put(d);
        rt_set_errno(-EINVAL);
        return -1;
    }
    result = dfs_file_lseek(d, offset);
    if (result < 0)
    {
        fd_put(d);
        rt_set_errno(result);
        return -1;
    }
    /* release the ref-count of fd */
    fd_put(d);
    return offset;
}
/**
* @brief 参考fflush
* @param {void} *handler 文件指针
* @return {*}
*/
int awk_file_flush_adapter(void *handler)
{
    struct dfs_fd *fd = (struct dfs_fd*)handler;
    int rc = -1;
    if (fd == NULL) {
        printf("awk_file_flush_adapter failed, handler null!\n");
        return rc;
    }
    rc = dfs_file_flush(fd);
    if (rc < 0) {
        printf("awk_file_flush_adapter failed, rc:%d\n", rc);
    }
    return rc;
}
/**
* @brief 文件是否存在
* @param {char} *path 文件路径
* @return {*}
*/
bool awk_file_exists_adapter(const char *path)
{
    int rc = 0;
    struct stat buf;
    memset(&buf, 0, sizeof(struct stat));
    rc = dfs_file_stat(path, &buf);
    if (rc < 0 || !S_ISREG(buf.st_mode))
    {
		printf("awk_file_exists_adapter, return false with path %s\n", path);
		return false;
	}
    else
    {
		printf("awk_file_exists_adapter, return true with path %s\n", path);
		return true;
	}
}
/**
* @brief 移除文件，参考remove
* @param {char} *path 路径
* @return {*}
*/
int awk_file_remove_adapter(const char *path)
{
	return dfs_file_unlink(path);
}
/**
* @brief 文件夹是否存在
* @param {char} *path 路径
* @return {*}
*/
bool awk_file_dir_exists_adapter(const char *path)
{
    int rc;
	struct stat entry;
    memset(&entry, 0, sizeof(struct stat));
	rc = dfs_file_stat(path, &entry);
	if (rc < 0 || !S_ISDIR(entry.st_mode))
    {
		printf("awk_file_dir_exists_adapter, return false with path %s\n",path);
		return false;
	}
    else
    {
        printf("awk_file_dir_exists_adapter, return true with path %s\n",path);
		return true;
	}
}
/**
* @brief 创建文件夹时回调，参考mkdir
* @param {char} *path 路径
* @param {uint16_t} model 权限
* @return {*}
*/
int awk_file_mkdir_adapter(const char *path, uint16_t model)
{
	int fd;
    struct dfs_fd *d;
    int result;

    fd = fd_new();
    if (fd == -1)
    {
        rt_set_errno(-ENOMEM);

        return -1;
    }
    d = fd_get(fd);
    result = dfs_file_open(d, path, O_DIRECTORY | O_CREAT);
    if (result < 0)
    {
        fd_put(d);
        fd_put(d);
        rt_set_errno(result);
        return -1;
    }
    dfs_file_close(d);
    fd_put(d);
    fd_put(d);
    return 0;
}
/**
* @brief 删除文件夹时回调，参考rmdir
* @param {char} *path 路径
* @return {*}
*/
int awk_file_rmdir_adapter(const char *path)
{
	return dfs_file_unlink(path);
}
/**
* @brief 打开文件夹时的回调，参考opendir
* @param {char} *path 路径
* @return {*}
*/
void* awk_file_opendir_adapter(const char *path)
{
    struct dfs_fd *d;
    int fd, result;
    DIR *t;
    t = NULL;
    /* allocate a fd */
    fd = fd_new();
    if (fd == -1)
    {
        rt_set_errno(-ENOMEM);
        return NULL;
    }
    d = fd_get(fd);

    result = dfs_file_open(d, path, O_RDONLY | O_DIRECTORY);
    if (result >= 0)
    {
        /* open successfully */
        t = (DIR *) rt_malloc(sizeof(DIR));
        if (t == NULL)
        {
            dfs_file_close(d);
            fd_put(d);
        }
        else
        {
            rt_memset(t, 0, sizeof(DIR));
            t->fd = fd;
        }
        fd_put(d);
        return ((void *)t);
    }
    /* open failed */
    fd_put(d);
    fd_put(d);
    rt_set_errno(result);
    return NULL;
}
/**
* @brief 关闭文件夹时的回调
* @param {void} *dir 文件夹指针
* @return {*}
*/
int awk_file_closedir_adapter(void *dir)
{
    int result;
    struct dfs_fd *fd;
    DIR *d = (DIR *)dir;
    fd = fd_get(d->fd);
    if (fd == NULL)
    {
        rt_set_errno(-EBADF);
        return -1;
    }
    result = dfs_file_close(fd);
    fd_put(fd);
    fd_put(fd);
    rt_free(d);
    if (result < 0)
    {
        rt_set_errno(result);

        return -1;
    }
    else
        return 0;
}
/**
* @brief 读文件夹的内容
* @param {void} *dir 文件夹指针
* @param {awk_readdir_result} result 填充读取的结果
* @return {成功或失败}
*/
bool awk_file_readdir_adapter(void *dir, awk_readdir_result *result)
{
    if (dir == NULL || result == NULL) {
        rt_set_errno(-EINVAL);
        return false;
    }
    
    memset(result, 0, sizeof(awk_readdir_result));
    result->nodes = NULL;    
    result->size = 0;

    DIR *dir_stream = (DIR *)dir;
    struct dirent *entry = NULL;
    struct stat file_stat;

    while ((entry = readdir(dir_stream)) != NULL)
    {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }

        char full_path[256]; 
        snprintf(full_path, sizeof(full_path), "%s", entry->d_name);
        if (stat(full_path, &file_stat) != 0)
        {
            printf("获取文件属性失败：%s(错误码:%ld)\n", full_path, rt_get_errno());
            continue; // 跳过属性获取失败的文件，继续遍历
        }
        awk_file_node *temp_nodes = (awk_file_node *)realloc(result->nodes, (result->size + 1) * sizeof(awk_file_node));
        if (temp_nodes == NULL)
        {
            printf("内存分配失败：无法存储文件节点信息\n");
            // 释放已分配的内存，避免泄露
            if (result->nodes != NULL)
            {
                free(result->nodes);
                result->nodes = NULL;
            }
            result->size = 0;
            return false;
        }
        result->nodes = temp_nodes;
        awk_file_node *cur_node = &result->nodes[result->size];
        strncpy(cur_node->file_name, entry->d_name, sizeof(cur_node->file_name) - 1);
        cur_node->file_name[sizeof(cur_node->file_name) - 1] = '\0';
        cur_node->file_size = (size_t)file_stat.st_size;

        result->size++;
    }
    return true;
}
/**
* @brief 获取文件大小时的回调
* @param {char} *path 路径
* @return {*}
*/
size_t awk_file_get_size_adapter(const char *path)
{
    struct stat file_stat;
    int ret;

    ret = stat(path, &file_stat);
    if (ret != 0)
    {
        int err = rt_get_errno();  // 获取具体错误码
        printf("awk_file_get_size_adapter: stat failed, path=%s, err=%d\n", path, err);
        rt_set_errno(err);         // 保留错误码，供上层调用者查询
        return 0;
    }
    return (size_t)file_stat.st_size;
}
/**
* @brief 获取文件最后访问的回调
* @param {char} *path 路径
* @return {*}
*/
long awk_file_get_last_access_adapter(const char *path)
{
    struct stat statbuf;
    if(stat(path, &statbuf) != 0)
    {
        printf("awk_file_get_last_access_adapter fail\n");
        return -1;
    }
    return (long)statbuf.st_atime;
}
/**
* @brief 重命名文件，参考rename
* @param {char} *old_name
* @param {char} *new_name
* @return {*}
*/
int awk_file_rename_adapter(const char *old_name, const char *new_name)
{
    return rename(old_name, new_name);
}
/**
* @brief  解压适配接口
* @param {char} *zip_file 压缩文件路径
* @param {char} *out_dir 输出文件目录
* @return {*} 成功或失败
*/
#include "miniz.h"
#include "miniz_zip.h"
#include <stdio.h>
#include <string.h>
static int is_directory(const char *path) {
    struct stat info;
    return (stat(path, &info) == 0 && S_ISDIR(info.st_mode));
}
static bool create_directory(const char *dir_path)
{
    char path[RT_NAME_MAX] = {0};
    size_t len = strlen(dir_path);
    for (size_t i = 0; i < len; i++) {
        path[i] = dir_path[i];
        if (path[i] == '/' || i == len - 1) { // 遇到路径分隔符或末尾时尝试创建目录
            path[i] = '\0';
            if (is_directory(path) == 0) { // 目录不存在
                if (mkdir(path, 0777) != 0) { // 创建目录（0777 为可读可写可执行权限）
                    rt_kprintf("Failed to create directory: %s\n", path);
                    return false;
                }
            }
            path[i] = dir_path[i];
        }
    }
    return true;
}
bool awk_file_unzip_adapter(const char *zip_file, const char *out_dir)
{
    if (!create_directory(out_dir)) {
        rt_kprintf("Failed to create output directory: %s\n", out_dir);
        return false;
    }

    //初始化 miniz ZIP 归档结构
    mz_zip_archive zip_arc;
    memset(&zip_arc, 0, sizeof(zip_arc));

    //打开 ZIP 文件（使用 RT-Thread 文件系统的路径）
    if (!mz_zip_reader_init_file(&zip_arc, zip_file, 0)) {
        printf("Failed to open ZIP file: %s\n", zip_file);
        return false;
    }

    //遍历 ZIP 内所有文件条目
    int file_count = (int)mz_zip_reader_get_num_files(&zip_arc);
    for (int i = 0; i < file_count; i++) {
        mz_zip_archive_file_stat file_stat;
        char entry_name[256] = {0};

        //获取文件条目信息
        if (!mz_zip_reader_file_stat(&zip_arc, i, &file_stat)) {
            rt_kprintf("Failed to get file info for entry %d\n", i);
            continue;
        }
        rt_strncpy(entry_name, file_stat.m_filename, sizeof(entry_name) - 1);

        //拼接输出文件路径
        char out_file_path[RT_NAME_MAX] = {0};
        rt_snprintf(out_file_path, sizeof(out_file_path), "%s/%s", out_dir, entry_name);

        //区分目录和文件
        if (entry_name[strlen(entry_name) - 1] == '/')
        {
            //目录：创建对应子目录
            if (!create_directory(out_file_path))
            {
                mz_zip_reader_end(&zip_arc);
                return false;
            }
        } 
        else 
        {
            //文件：解压到目标路径
            void *uncompressed_data = rt_malloc(file_stat.m_uncomp_size); // 使用 RT-Thread 内存分配
            if (uncompressed_data == NULL) 
            {
                rt_kprintf("Memory allocation failed for file: %s\n", entry_name);
                mz_zip_reader_end(&zip_arc);
                return false;
            }

            //读取并解压文件内容到内存
            if (!mz_zip_reader_extract_to_mem(&zip_arc, i, uncompressed_data, file_stat.m_uncomp_size, 0)) 
            {
                rt_free(uncompressed_data);
                rt_kprintf("Failed to unzip file: %s\n", entry_name);
                mz_zip_reader_end(&zip_arc);
                return false;
            }

            //将内存数据写入输出文件
            FILE *out_file = fopen(out_file_path, "wb");
            if (out_file == NULL) 
            {
                rt_free(uncompressed_data);
                rt_kprintf("Failed to open output file: %s\n", out_file_path);
                mz_zip_reader_end(&zip_arc);
                return false;
            }
            fwrite(uncompressed_data, 1, file_stat.m_uncomp_size, out_file);
            fclose(out_file);
            rt_free(uncompressed_data);
        }
    }
    //关闭 ZIP 归档
    mz_zip_reader_end(&zip_arc);
    printf("[%s] in, zip_file: %s, outdir: %s\n", __func__, zip_file, out_dir);
    return true;
}
    
/**
*获取系统时间 
*/
#include <drivers/rtc.h>
uint64_t awk_get_system_time_adapter(void)
{
    time_t timestamp = time(RT_NULL);
    if (timestamp == (time_t)-1)
    {
        rt_kprintf("获取时间戳失败\n");
        return 0;
    }
    return (uint32_t)timestamp;
}
/**
 * @brief print回调，参考printf
 * @param {char*} __fmt
 * @return {*}
 */
int awk_printf_adapter(const char* __fmt, ...)
{
    char log_buf[512] = {0};
	va_list valist;
	int ret;

    va_start(valist,__fmt);
    ret = vsnprintf(log_buf, sizeof(log_buf), __fmt, valist);
    printf("\n==awk==:%s\n", log_buf);
    va_end(valist);

	return ret;
}
/**
 * @brief 发送请求，请求的处理可以在异步线程中发起
 * @param request aos请求类
 * @param callback 返回结果回调接口
 * @return 请求id 请求id不能重复，可以自增处理
 */
#include "lwip/apps/http_client.h"
#include "lwip/dns.h"
/**
 * @brief 接收到header后回调，最多只需回调一次，需要包含响应的头信息，header为必填
 */
void awk_on_receive_header(awk_http_response_callback_t *callback, const awk_http_response_t *response)
{
    printf("收到响应头: %s, 状态码：%d\n", (char *)response->headers.data, response->status_code);
}
/**
 * @brief 接收到body后回调，根据body大小，可回调多次，body为必填
 */
void awk_on_receive_body(awk_http_response_callback_t *callback, const awk_http_response_t *response)
{
    printf("收到 body 数据，长度：%ld, 内容: %s\n", response->body->length, response->body->buffer);
}
/**
 * @brief 请求数据失败后回调
 */
void awk_on_fail(awk_http_response_callback_t *callback, const awk_http_response_t *response, int32_t error)
{
    printf("请求失败，错误码：%d\n", error);
}
/**
 * @brief 所有数据返回成功后回调，最多只回调一次，可以不携带body，header数据
 */
void awk_on_success(awk_http_response_callback_t *callback, const awk_http_response_t *response)
{
    printf("请求成功完成\n");
}
/**
 * @brief 取消请求后，如果请求仍然在队列中，则回调该方法，最多只会回调一次
 */
void awk_on_canceled(awk_http_response_callback_t *callback, const awk_http_response_t *response)
{
    printf("请求已取消\n");
}
awk_http_response_callback_t awk_cb = {
    .on_receive_header = awk_on_receive_header,
    .on_receive_body = awk_on_receive_body,
    .on_fail = awk_on_fail,
    .on_success = awk_on_success,
    .on_canceled = awk_on_canceled
};
struct awk_cb_ctx{
    char *url;
    uint32_t request_id;
    awk_http_buffer_t *body;
    awk_http_header_t headers;
    uint32_t status_code;
};
typedef struct {
    httpc_connection_t httpc_conn; // 原LwIP的HTTP连接配置
    struct awk_cb_ctx *awk_ctx;     // 自定义业务参数（如用户数据、缓冲区等）
} httpc_context_t;
static struct awk_cb_ctx *awk_clinent[5] = {0};
static int find_free_request_id(void)
{
    for (int i = 0; i < 5; i++)
    {
        if (awk_clinent[i] == RT_NULL)
        {
            return i;
        }
    }
    return -1;
}
static void trim_whitespace(char *str) {
    int len = strlen(str);
    int i = 0;
    while (str[i] && str[i] <= ' ') i++;
    if (i > 0) memmove(str, str + i, len - i + 1);
    len = strlen(str);
    while (len > 0 && str[len-1] <= ' ') len--;
    str[len] = '\0';
}
char* safe_strdup(const char* s)
{
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char* p = malloc(len);
    if (p) {
        memcpy(p, s, len);
    }
    return p;
}
//http_headers回调函数
static err_t http_headers_done_cb(httpc_state_t *connection, void *arg, struct pbuf *hdr, u16_t hdr_len, u32_t content_len)
{
    httpc_context_t *ctx = (httpc_context_t *)arg;
    if(ctx == NULL)
        return ERR_OK;
    struct awk_cb_ctx *awk_ctx = ctx->awk_ctx;
    
    // 1. 获取原始头部数据（字节流）
    char *header_data = (char*)hdr->payload;
    int header_size = hdr_len;

    // 2. 分割成多行（每行是一个头）
    char *line = header_data;
    int line_start = 0;
    int line_end = 0;

    awk_map_http_header_t *headers = &awk_ctx->headers;
    headers->size = 0;
    headers->data = NULL;

    // 临时缓冲区用于存储解析后的 key-value
    char key[256], value[256];

    while (line_start < header_size) {
        // 查找换行符 \r\n
        while (line_end < header_size && line[line_end] != '\n') {
            line_end++;
        }

        if (line_end >= header_size) break;

        // 提取一行
        int line_len = line_end - line_start;
        if (line_len <= 0) {
            line_start = line_end + 1;
            line_end = line_start;
            continue;
        }

        char *line_buf = malloc(line_len + 1);
        memcpy(line_buf, line, line_len);
        line_buf[line_len] = '\0';

        // 忽略空行或状态行（如 "HTTP/1.1 200 OK"）
        if (strncmp(line_buf, "HTTP/", 5) == 0) {
            free(line_buf);
            line_start = line_end + 1;
            line_end = line_start;
            continue;
        }

        // 解析 key=value 格式
        char *colon = strchr(line_buf, ':');
        if (colon != NULL) {
            int klen = colon - line_buf;
            if (klen > 0 && klen < sizeof(key)) {
                strncpy(key, line_buf, klen);
                key[klen] = '\0';
                trim_whitespace(key);

                char *val = colon + 1;
                while (*val == ' ') val++;
                size_t vlen = strlen(val);
                if (vlen > 0 && vlen < sizeof(value)) {
                    strncpy(value, val, vlen);
                    value[vlen] = '\0';
                    trim_whitespace(value);

                    // 添加到 map 中
                    awk_pair_http_header_t *pair = malloc(sizeof(awk_pair_http_header_t));
                    pair->key = rt_strdup(key);
                    pair->value = rt_strdup(value);

                    // 动态扩容 data 数组
                    headers->size++;
                    headers->data = realloc(headers->data, headers->size * sizeof(awk_pair_http_header_t));
                    headers->data[headers->size - 1] = *pair;

                    free(pair);
                }
            }
        }

        free(line_buf);
        line_start = line_end + 1;
        line_end = line_start;
    }

    return ERR_OK;
}
//http_resul回调函数
static void http_result_cb(void *arg, httpc_result_t httpc_result, u32_t rx_content_len, u32_t srv_res, err_t err)
{
    httpc_context_t *ctx = (httpc_context_t *)arg;
    if(ctx == NULL)
        return ;
    struct awk_cb_ctx *awk_ctx = ctx->awk_ctx;
    awk_ctx->body->length = rx_content_len;
    awk_ctx->status_code = srv_res;
}
static err_t http_data_recv_cb(void *arg, struct altcp_pcb *conn, struct pbuf *buf, err_t err)
{
    if (err != ERR_OK || buf == NULL) {
        return ERR_OK;
    }

    // 从 arg 中获取存储 Body 的缓冲区（需提前初始化）
    httpc_context_t *ctx = (httpc_context_t *)arg;
    if(ctx == NULL)
        return ERR_OK;
    struct awk_cb_ctx *awk_ctx = ctx->awk_ctx;
    if (awk_ctx == NULL) {
        pbuf_free(buf);
        return ERR_OK;
    }
    // 拼接数据包到 Body 缓冲区
    pbuf_cat((struct puf*)(awk_ctx->body->buffer), buf);
    return ERR_OK;
}

uint64_t awk_aos_network_adapter_send_adapter(const awk_http_request_t *request, awk_http_response_callback_t *callback)
{
    printf("awk_aos_network_adapter_send_adapter, url: %s\n", request->url);
    //获取请求信息，通过http接口发送请求，获取返回值，调用回调函数
    struct awk_cb_ctx *ctx = rt_calloc(1, sizeof(struct awk_cb_ctx));
    ctx->request_id = find_free_request_id(); 
    awk_clinent[ctx->request_id] = ctx;

    httpc_context_t http_ctx;
    http_ctx.httpc_conn.headers_done_fn = http_headers_done_cb;
    http_ctx.httpc_conn.result_fn = http_result_cb;
    http_ctx.awk_ctx = ctx;
    char server_name[] = "restapi.amap.com";
    u16_t port = 80;
    char *uri = request->url;
    httpc_state_t *connection = NULL;
    err_t err = httpc_get_file_dns(server_name, port, uri, &(http_ctx.httpc_conn), http_data_recv_cb, &http_ctx, &connection);

    if (err != ERR_OK) {
        rt_kprintf("HTTP request failed: %d\n", err);
        rt_free(ctx);
        return -1;
    }
    
    return ctx->request_id;
}
/**
 * @brief 取消请求，需要在主流程线程中处理
 * @param request_id 需要取消请求的id
 */
void awk_aos_network_adapter_cancel_adapter(uint64_t request_id)
{
	printf("awk_aos_network_adapter_cancel_adapter, id: %ld\n", request_id);
    struct awk_cb_ctx *awk_cancel = awk_clinent[request_id];
    rt_free(awk_cancel);
}

void device_active_callback(bool result, int code, const char* msg)
{
	printf("device_active_callback, %d, code: %d, msg: %s\n", result, code, msg);
}

uint64_t awk_get_thread_id_adapter(void)
{
	uintptr_t thread_ptr = (uintptr_t)rt_thread_self();
    uint64_t thread_id = (uint64_t)thread_ptr;
	return thread_id;
}


