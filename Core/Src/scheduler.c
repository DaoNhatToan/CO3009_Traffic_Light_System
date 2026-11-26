#include "scheduler.h"
#include "stm32f1xx.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];

static uint32_t SCH_count = 0;
static uint32_t SCH_nextTaskID = 1;


static void SCH_Insert_Task(
    void (*pFunc)(void),
    uint32_t delay,
    uint32_t period,
    uint32_t taskID)
{
    uint32_t newDelay = delay;
    uint32_t index = 0;

    while (index < SCH_count &&
           newDelay >= SCH_tasks_G[index].Delay)
    {
        newDelay -= SCH_tasks_G[index].Delay;
        index++;
    }

    if (index < SCH_count)
    {
        SCH_tasks_G[index].Delay -= newDelay;
    }

    for (uint32_t i = SCH_count; i > index; i--)
    {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    SCH_tasks_G[index].pTask = pFunc;
    SCH_tasks_G[index].Delay = newDelay;
    SCH_tasks_G[index].Period = period;
    SCH_tasks_G[index].RunMe = 0;
    SCH_tasks_G[index].TaskID = taskID;

    SCH_count++;
}



void SCH_Init(void)
{
    __disable_irq();

    SCH_count = 0;
    SCH_nextTaskID = 1;

    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++)
    {
        SCH_tasks_G[i].pTask = 0;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
        SCH_tasks_G[i].TaskID = 0;
    }

    __enable_irq();
}


uint32_t SCH_Add_Task(
    void (*pFunc)(void),
    uint32_t DELAY,
    uint32_t PERIOD)
{
    if (pFunc == 0)
        return 0;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    if (SCH_count >= SCH_MAX_TASKS)
    {
        __set_PRIMASK(primask);
        return 0;
    }

    uint32_t newDelay = DELAY;
    uint32_t index = 0;

    while (index < SCH_count &&
           newDelay >= SCH_tasks_G[index].Delay)
    {
        newDelay -= SCH_tasks_G[index].Delay;
        index++;
    }

    if (index < SCH_count)
    {
        SCH_tasks_G[index].Delay -= newDelay;
    }

    for (uint32_t i = SCH_count; i > index; i--)
    {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    uint32_t newID = SCH_nextTaskID++;

    if (newID == 0)
        newID = SCH_nextTaskID++;

    SCH_tasks_G[index].pTask = pFunc;
    SCH_tasks_G[index].Delay = newDelay;
    SCH_tasks_G[index].Period = PERIOD;
    SCH_tasks_G[index].RunMe = 0;
    SCH_tasks_G[index].TaskID = newID;

    SCH_count++;

    __set_PRIMASK(primask);

    return newID;
}



uint8_t SCH_Delete_Task(uint32_t taskID)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t index = 0;

    while (index < SCH_count &&
           SCH_tasks_G[index].TaskID != taskID)
    {
        index++;
    }

    if (index == SCH_count)
    {
        __set_PRIMASK(primask);
        return 0;
    }

    if (index + 1 < SCH_count)
    {
        SCH_tasks_G[index + 1].Delay +=
            SCH_tasks_G[index].Delay;
    }

    for (uint32_t i = index; i < SCH_count - 1; i++)
    {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    SCH_count--;

    SCH_tasks_G[SCH_count].pTask = 0;
    SCH_tasks_G[SCH_count].Delay = 0;
    SCH_tasks_G[SCH_count].Period = 0;
    SCH_tasks_G[SCH_count].RunMe = 0;
    SCH_tasks_G[SCH_count].TaskID = 0;

    __set_PRIMASK(primask);

    return 1;
}


void SCH_Update(void)
{
    if (SCH_count == 0)
        return;

    if (SCH_tasks_G[0].Delay > 0)
    {
        SCH_tasks_G[0].Delay--;
    }

    if (SCH_tasks_G[0].Delay == 0)
    {
        SCH_tasks_G[0].RunMe = 1;
    }
}


void SCH_Dispatch_Tasks(void)
{
    while (1)
    {
        uint32_t primask = __get_PRIMASK();
        __disable_irq();

        if (SCH_count == 0 ||
            SCH_tasks_G[0].Delay > 0)
        {
            __set_PRIMASK(primask);
            break;
        }

        void (*taskFunction)(void) =
            SCH_tasks_G[0].pTask;

        uint32_t taskPeriod =
            SCH_tasks_G[0].Period;

        uint32_t taskID =
            SCH_tasks_G[0].TaskID;

        for (uint32_t i = 0; i < SCH_count - 1; i++)
        {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }

        SCH_count--;

        SCH_tasks_G[SCH_count].pTask = 0;
        SCH_tasks_G[SCH_count].Delay = 0;
        SCH_tasks_G[SCH_count].Period = 0;
        SCH_tasks_G[SCH_count].RunMe = 0;
        SCH_tasks_G[SCH_count].TaskID = 0;

        __set_PRIMASK(primask);

        if (taskFunction != 0)
        {
            taskFunction();
        }

        if (taskPeriod > 0)
        {
            SCH_Add_Task(taskFunction, taskPeriod, taskPeriod);
        }
    }
}



