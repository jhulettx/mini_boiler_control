/*******************************************************************************
 * Filename:     lib_ringbuffer.c
 *
 * Author:       Saheblal Bagwan
 * email:        bagwan@buildstorm.com
 *
 * Description:
 *               Contains wrapper functions to implement ring-buffer.
 *******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include <string.h> //Malloc functions
#include <stdlib.h>
#include "lib_ringbuffer.h"
#include "lib_utils.h"

/**
 * @brief  This function initialises the ring buffer.
 * @retval None
 */
uint8_t RB_init(rb_st *ps_rb, uint16_t sizeOfElement_u16, uint16_t noOfElements_u16)
{
    uint8_t initStatus_b8 = FALSE;
    if (noOfElements_u16 && sizeOfElement_u16)
    {
        ps_rb->head_u16 = 0;
        ps_rb->tail_u16 = 0;
        ps_rb->writeCount_u16 = 0;
        ps_rb->readCount_u16 = 0;

        ps_rb->pBuffer_u8 = (uint8_t *)malloc(noOfElements_u16 * sizeOfElement_u16);
        if (ps_rb->pBuffer_u8)
        {
            ps_rb->maxRbElements_u16 = noOfElements_u16;
            ps_rb->elemetSize_u16 = sizeOfElement_u16;
            initStatus_b8 = TRUE;
        }
        else
        {
            ps_rb->maxRbElements_u16 = 0;
            ps_rb->elemetSize_u16 = 0;
        }
    }

    return initStatus_b8;
}

/**
 * @brief  This function frees momory in the ring buffer.
 * @retval None
 */
void RB_free(rb_st *ps_rb)
{
    ps_rb->maxRbElements_u16 = 0;
    RB_clear(ps_rb);
    if (ps_rb->pBuffer_u8)
    {
        free(ps_rb->pBuffer_u8);
        ps_rb->pBuffer_u8 = NULL;
    }
}

/**
 * @brief  This function clears the ring buffer.
 * @retval None
 */
void RB_clear(rb_st *ps_rb)
{
    ps_rb->writeCount_u16 = 0;
    ps_rb->readCount_u16 = 0;
    ps_rb->head_u16 = 0;
    ps_rb->tail_u16 = 0;
}

/**
 * @brief  This function returns bytes available in the ring buffer.
 * @retval Available number of bytes
 */
uint16_t RB_available(rb_st *ps_rb)
{
    return (ps_rb->maxRbElements_u16 && (ps_rb->writeCount_u16 > ps_rb->readCount_u16)) ? (ps_rb->writeCount_u16 - ps_rb->readCount_u16) : 0;
}

/**
 * @brief  This function returns bytes of space available in the ring buffer.
 * @retval Available number of bytes of space
 */
uint16_t RB_hasSpace(rb_st *ps_rb)
{
    if (ps_rb->maxRbElements_u16)
    {
        return ps_rb->maxRbElements_u16 - RB_available(ps_rb);
    }
    else
    {
        //        PRINTF("\n\r ringBuffer not initialized");
        return 0;
    }
}

/**
 * @brief  This function writes data to the ring buffer.
 * @param  dataPoint byte to be written in ring buffer.
 * @retval None
 */
uint8_t RB_write(rb_st *ps_rb, void *pBuffer)
{
    uint8_t writeSuccess_b8 = FALSE;
    if (RB_hasSpace(ps_rb)) // Check to ensure memory was allocated for ring buffer
    {
        if (ps_rb->writeCount_u16 == ps_rb->readCount_u16)
        {
            RB_clear(ps_rb);
        }

        if (ps_rb->elemetSize_u16 == 1) // Single byte, no need for memcpy
        {
            uint8_t *ptr = (uint8_t *)pBuffer;
            ps_rb->pBuffer_u8[ps_rb->head_u16] = *ptr;
        }
        else
        {
            uint8_t *pBuffer_u8 = (uint8_t *)(&ps_rb->pBuffer_u8[ps_rb->head_u16 * ps_rb->elemetSize_u16]);
            memcpy(pBuffer_u8, pBuffer, ps_rb->elemetSize_u16);
        }

        ps_rb->head_u16 = (ps_rb->head_u16 + 1) % ps_rb->maxRbElements_u16;
        ps_rb->writeCount_u16++;
        writeSuccess_b8 = TRUE;
    }
    // else
    // {
    //     PRINTF(" **  Failed head:%d tail:%d", ps_rb->head_u16, ps_rb->tail_u16);
    // }

    return writeSuccess_b8;
}

/**
 * @brief  This function reads first available byte of the modem ring buffer.
 * @retval First available byte of the modem ring buffer
 */
uint8_t RB_read(rb_st *ps_rb, void *pBuffer)
{
    uint8_t readSuccess_b8 = FALSE;
    if (RB_available(ps_rb))
    {
        if (ps_rb->elemetSize_u16 == 1) // single byte, no need for memcpy
        {
            uint8_t *ptr = (uint8_t *)pBuffer;
            *ptr = ps_rb->pBuffer_u8[ps_rb->tail_u16];
        }
        else
        {
            uint8_t *bufferPtr = (uint8_t *)(&ps_rb->pBuffer_u8[ps_rb->tail_u16 * ps_rb->elemetSize_u16]);
            memcpy(pBuffer, bufferPtr, ps_rb->elemetSize_u16);
        }
        ps_rb->tail_u16 = (ps_rb->tail_u16 + 1) % ps_rb->maxRbElements_u16;
        ps_rb->readCount_u16++;
        readSuccess_b8 = TRUE;
    }

    return readSuccess_b8;
}

uint16_t RB_writeChunk(rb_st *ps_rb, void *pBuffer, uint16_t buffLen_u16)
{
    uint16_t remainingLen_u16 = RB_hasSpace(ps_rb);
    uint16_t copiedLen_u16 = 0;

    if (remainingLen_u16) // Check to ensure memory was allocated for ring buffer
    {
        if (ps_rb->writeCount_u16 == ps_rb->readCount_u16)
        {
            RB_clear(ps_rb);
        }

        uint8_t *ptr = (uint8_t *)pBuffer;

        for (uint16_t index_u16 = 0; (index_u16 < buffLen_u16) && remainingLen_u16; index_u16++, remainingLen_u16--)
        {
            ps_rb->pBuffer_u8[ps_rb->head_u16++] = ptr[index_u16];
            if (ps_rb->head_u16 == ps_rb->maxRbElements_u16)
            {
                ps_rb->head_u16 = 0;
            }
            copiedLen_u16++;
            // remainingLen_u16--;
            // if (!remainingLen_u16)
            // {
            //     break;
            // }
        }

        ps_rb->writeCount_u16 += copiedLen_u16;
    }
    // else
    // {
    //     PRINTF(" **  Failed head:%d tail:%d", ps_rb->head_u16, ps_rb->tail_u16);
    // }

    return copiedLen_u16;
}

uint16_t RB_readChunk(rb_st *ps_rb, void *pBuffer, uint16_t buffLen_u16)
{
    uint16_t available_u16 = RB_available(ps_rb);
    uint16_t copiedLen_u16 = 0;

    if (available_u16)
    {
        uint8_t *ptr = (uint8_t *)pBuffer;

        for (uint16_t index_u16 = 0; (index_u16 < buffLen_u16) && available_u16; index_u16++, available_u16--)
        {
            ptr[index_u16] = ps_rb->pBuffer_u8[ps_rb->tail_u16++];
            if (ps_rb->tail_u16 == ps_rb->maxRbElements_u16)
            {
                ps_rb->tail_u16 = 0;
            }
            copiedLen_u16++;
            // available_u16--;
            // if (!available_u16)
            // {
            //     break;
            // }
        }

        ps_rb->readCount_u16 += copiedLen_u16;
    }

    return copiedLen_u16;
}
