#include <stdio.h>
#include <syslog.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]){
    int ret = 0;
    int l_errno = 0;
    openlog("writer", LOG_PID, LOG_USER);

    if(argc != 3 || argv[1][0] == '\0')
    {
        fprintf(stderr, "Error: Wrong number of argurments or missing path to the file\n");
        ret = 1;
    }
    else
    {
        FILE *fp = fopen(argv[1], "w");
        if(fp == NULL)
        {
            l_errno = errno;
            fprintf(stderr, "Error: File operation failed: %s\n", strerror(l_errno));
            syslog(LOG_ERR, "File operation failed: %s", strerror(l_errno));
            ret = 1;
        }
        else
        {
            int state = 0;
            syslog(LOG_DEBUG, "Open file successfull: %s", argv[1]);  
            state = fputs(argv[2], fp);
            if(state == EOF)
            {
                l_errno = errno;
                fprintf(stderr, "Error: error during writing :%s\n", strerror(l_errno));
                syslog(LOG_ERR, "Write operation failed: %s", strerror(l_errno));
                ret = 1;
            }

            state = fclose(fp);
            if(state == EOF)
            {
                l_errno = errno;
                fprintf(stderr, "Close operation failed: %s\n", strerror(l_errno));
                syslog(LOG_ERR, "Close operation failed: %s", strerror(l_errno));
                ret = 1;
            }
            else
            {
                if(ret == 0)
                    syslog(LOG_DEBUG, "Writing %s to %s", argv[2], argv[1]);
            }
        }
    }
    closelog();
    return ret;
}