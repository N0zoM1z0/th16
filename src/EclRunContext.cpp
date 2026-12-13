// ECL argument decoding: an argument flagged in variable_mask names a local
// (>= 0, a byte offset from the frame base), a stack entry (-1 to -100,
// counted back from the top) or a global variable of the VM (the rest).
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <xmmintrin.h>

#include "Ecl.h"
#include "Rng.h"
#include "ZunAsm.h"
#include "ZunMath.h"

static_assert(sizeof(EclRunContext) == 0x11e8, "EclRunContext size");

// Frame-local values use the same four-byte payload as expression entries.
static __forceinline EclStackItem *local_word(EclStack &stack, i32 offset)
{
    return stack.word_at(stack.base_offset + offset);
}

// The current instruction's integer argument index, resolving variables.
// FUNCTION: TH16 0x473c90
i32 EclRunContext::get_int_arg(int index)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        i32 value = ins->args[index].i;
        if (value >= 0)
        {
            return *(i32 *)((u8 *)stack.data + stack.base_offset + value);
        }
        // The first bound reads the argument again: on the same variable
        // both bounds merge into one unsigned range check, while the
        // original compares twice. The result variable, assigned on every
        // path, keeps the type in a register as in the original.
        if (ins->args[index].i <= -1 && value >= -100)
        {
            EclStackEntry *entry = stack.entry_at(stack.stack_offset) + value;
            EclStackItem item = entry->value;
            EclStackValueKind type = entry->type;
            i32 result;
            if (type == ECL_STACK_FLOAT)
            {
                result = (i32)item.f;
            }
            else if (type == ECL_STACK_INTEGER)
            {
                result = item.i;
            }
            else
            {
                result = item.i;
            }
            return result;
        }
        return vm->get_int_global(value);
    }
    return ins->args[index].i;
}

// The current instruction's float argument index, resolving variables.
// FUNCTION: TH16 0x473d40
HARNESS_CALLED f32 LTCG_VECTORCALL EclRunContext::get_float_arg(EclFloatArgIndex index)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index.value))
    {
        f32 value = ins->args[index.value].f;
        if (value >= 0.0f)
        {
            return local_word(stack, (i32)value)->f;
        }
        if (value <= -1.0f && value >= -100.0f)
        {
            EclStackEntry *entry =
                stack.entry_at(stack.stack_offset - (i32)(-value * sizeof(EclStackEntry)));
            EclStackItem item = entry->value;
            if (entry->type != ECL_STACK_FLOAT && entry->type == ECL_STACK_INTEGER)
            {
                return (f32)item.i;
            }
            return item.f;
        }
        return vm->get_float_global((i32)value);
    }
    return ins->args[index.value].f;
}

// Resolves an integer argument that was already read from the bytecode.
// FUNCTION: TH16 0x473e40 NATURAL_LINK
i32 EclRunContext::get_int_arg_given_value(int index, i32 value)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        if (value >= 0)
        {
            return local_word(stack, value)->i;
        }
        if (value <= -1 && value >= -100)
        {
            stack.peek((i32)((u32)value << 3), &value, ECL_STACK_INTEGER);
            return value;
        }
        return vm->get_int_global(value);
    }
    return value;
}

// FUNCTION: TH16 0x473ef0
HARNESS_CALLED f32 EclRunContext::get_float_arg_given_value(int index, f32 value)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        if (value >= 0.0f)
        {
            return local_word(stack, (i32)value)->f;
        }
        if (value <= -1.0f && value >= -100.0f)
        {
            EclStackEntry *entry =
                stack.entry_at(stack.stack_offset - (i32)(-value * sizeof(EclStackEntry)));
            EclStackItem item = entry->value;
            if (entry->type != ECL_STACK_FLOAT && entry->type == ECL_STACK_INTEGER)
            {
                return (f32)item.i;
            }
            return item.f;
        }
        return vm->get_float_global((i32)value);
    }
    return value;
}

// get_int_arg, popping a stack reference.
// FUNCTION: TH16 0x473fe0
HARNESS_CALLED i32 EclRunContext::pop_int_arg(int index)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        i32 value = ins->args[index].i;
        if (value >= 0)
        {
            return *(i32 *)((u8 *)stack.data + stack.base_offset + value);
        }
        // As in get_int_arg (matching).
        if (ins->args[index].i <= -1 && value >= -100)
        {
            stack.stack_offset -= sizeof(EclStackItem);
            EclStackItem item = *stack.word_at(stack.stack_offset);
            stack.stack_offset -= sizeof(EclStackItem);
            EclStackValueKind type = stack.entry_at(stack.stack_offset)->type;
            // As in get_int_arg (matching).
            i32 result;
            if (type == ECL_STACK_FLOAT)
            {
                result = (i32)item.f;
            }
            else if (type == ECL_STACK_INTEGER)
            {
                result = item.i;
            }
            else
            {
                result = item.i;
            }
            return result;
        }
        return vm->get_int_global(value);
    }
    return ins->args[index].i;
}

// get_float_arg, popping a stack reference.
// FUNCTION: TH16 0x474090
HARNESS_CALLED f32 EclRunContext::pop_float_arg(int index)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        f32 value = ins->args[index].f;
        if (value >= 0.0f)
        {
            return local_word(stack, (i32)value)->f;
        }
        if (value <= -1.0f && value >= -100.0f)
        {
            // Read as an int, as in pop_float_arg_given_value.
            stack.stack_offset -= 4;
            i32 item = stack.word_at(stack.stack_offset)->i;
            stack.stack_offset -= 4;
            EclStackValueKind type = stack.entry_at(stack.stack_offset)->type;
            f32 result;
            if (type == ECL_STACK_FLOAT)
            {
                result = *(f32 *)&item;
            }
            else if (type == ECL_STACK_INTEGER)
            {
                result = (f32)item;
            }
            else
            {
                result = *(f32 *)&item;
            }
            return result;
        }
        return vm->get_float_global((i32)value);
    }
    return ins->args[index].f;
}

// FUNCTION: TH16 0x474180
i32 EclRunContext::pop_int_arg_given_value(int index, i32 value)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        if (value >= 0)
        {
            return local_word(stack, value)->i;
        }
        if (value <= -1 && value >= -100)
        {
            stack.stack_offset -= sizeof(EclStackItem);
            EclStackItem item = *stack.word_at(stack.stack_offset);
            stack.stack_offset -= sizeof(EclStackItem);
            EclStackValueKind type = stack.entry_at(stack.stack_offset)->type;
            // As in get_int_arg (matching).
            i32 result;
            if (type == ECL_STACK_FLOAT)
            {
                result = (i32)item.f;
            }
            else if (type == ECL_STACK_INTEGER)
            {
                result = item.i;
            }
            else
            {
                result = item.i;
            }
            return result;
        }
        return vm->get_int_global(value);
    }
    return value;
}

// FUNCTION: TH16 0x474240
HARNESS_CALLED f32 EclRunContext::pop_float_arg_given_value(int index, f32 value)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        if (value >= 0.0f)
        {
            return local_word(stack, (i32)value)->f;
        }
        if (value <= -1.0f && value >= -100.0f)
        {
            // The entry is read as an int and reinterpreted for the float
            // return; through EclStackItem the registers come out swapped.
            stack.stack_offset -= 4;
            i32 item = stack.word_at(stack.stack_offset)->i;
            stack.stack_offset -= 4;
            EclStackValueKind type = stack.entry_at(stack.stack_offset)->type;
            f32 result;
            if (type == ECL_STACK_FLOAT)
            {
                result = *(f32 *)&item;
            }
            else if (type == ECL_STACK_INTEGER)
            {
                result = (f32)item;
            }
            else
            {
                result = *(f32 *)&item;
            }
            return result;
        }
        return vm->get_float_global((i32)value);
    }
    return value;
}

// FUNCTION: TH16 0x474330
HARNESS_CALLED i32 *EclRunContext::get_int_arg_ptr(int index)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        i32 value = ins->args[index].i;
        if (value >= 0)
        {
            return &local_word(stack, ins->args[index].i)->i;
        }
        return vm->get_int_global_ptr(value);
    }
    return NULL;
}

// FUNCTION: TH16 0x4743a0
f32 *EclRunContext::get_float_arg_ptr(int index)
{
    EclRawInstr *ins = current_instr();
    if (ins->variable_mask & (1 << index))
    {
        f32 value = ins->args[index].f;
        if (value >= 0.0f)
        {
            return &local_word(stack, (i32)value)->f;
        }
        return vm->get_float_global_ptr((i32)value);
    }
    return NULL;
}

// Adds an .ecl file: merges its subroutines into the table, kept sorted by
// name, and loads its includes. Returns the file's index, -1 if it is not
// an ECL file.
// TODO: this and name swap registers (edi/ebx), and the original keeps the NULL check before free.
// FUNCTION: TH16 0x474530
int SptResourceInf::load_ecl_data(void *data)
{
    file_data_pointers[file_count] = static_cast<EclRawFile *>(data);
    EclRawFile *file = file_data_pointers[file_count];
    if (file->magic != 'TPCS')
    {
        file_data_pointers[file_count] = NULL;
        return -1;
    }
    if (file->version != 1)
    {
        file_data_pointers[file_count] = NULL;
        return -1;
    }
    u32 *offsets = file->subroutine_offsets();
    char *name = (char *)(offsets + file->sub_count);
    // The new count is computed in a register and also gives the size.
    i32 total = subroutine_count + file->sub_count;
    subroutine_count = total;
    EclSubroutinePtrs *old = subroutines;
    subroutines = (EclSubroutinePtrs *)malloc(total * sizeof(EclSubroutinePtrs));
    if (old == NULL)
    {
        for (i32 i = 0; i < subroutine_count; i++)
        {
            subroutines[i].bytecode = (u8 *)file_data_pointers[file_count] + *offsets;
            subroutines[i].name = name;
            name += strlen(name) + 1;
            offsets++;
        }
    }
    else
    {
        i32 count = subroutine_count - file_data_pointers[file_count]->sub_count;
        memcpy(subroutines, old, count * sizeof(EclSubroutinePtrs));
        if (old != NULL)
        {
            free(old);
        }
        for (i32 i = 0; i < file_data_pointers[file_count]->sub_count; i++)
        {
            i32 j;
            for (j = 0; j < count; j++)
            {
                if (strcmp(name, subroutines[j].name) <= 0)
                {
                    break;
                }
            }
            for (i32 k = subroutine_count - 1; k > j; k--)
            {
                subroutines[k] = subroutines[k - 1];
            }
            subroutines[j].bytecode = (u8 *)file_data_pointers[file_count] + *offsets;
            subroutines[j].name = name;
            name += strlen(name) + 1;
            count++;
            offsets++;
        }
    }
    i32 index = file_count++;
    file = file_data_pointers[index];
    if (file->include_length != 0)
    {
        load_includes(file->include_data());
    }
    return index;
}

// Index of the named subroutine (binary search), -1 if there is none.
// FUNCTION: TH16 0x474740
int SptResourceInf::find_sub_by_name(const char *name) throw()
{
    // The subroutine table is sorted by name.
    i32 lo = 0;
    i32 hi = subroutine_count - 1;
    while (lo <= hi)
    {
        i32 mid = lo + (hi - lo) / 2;
        i32 cmp = strcmp(name, subroutines[mid].name);
        if (cmp == 0)
        {
            return mid;
        }
        if (cmp < 0)
        {
            hi = mid - 1;
        }
        else
        {
            lo = mid + 1;
        }
    }
    return -1;
}

// FUNCTION: TH16 0x4747d0
HARNESS_CALLED EclRawInstr *EclRunContext::get_subroutine_ptr()
{
    return current_instr();
}

// FUNCTION: TH16 0x474810
HARNESS_CALLED i32 EclStack::enter(i32 size)
{
    // The frame base is read through a pointer of its own: that keeps its
    // load after the new stack_offset is stored, as in the original.
    i32 *base = &base_offset;
    i32 old_offset = stack_offset;
    if (size + stack_offset >= 0x1000)
    {
        return -1;
    }
    stack_offset += size;
    EclStackItem *saved_base = word_at(stack_offset);
    saved_base->i = *base;
    stack_offset += 4;
    *base = old_offset;
    return 0;
}

// FUNCTION: TH16 0x474860
HARNESS_CALLED i32 EclStack::ecl_return()
{
    stack_offset -= 4;
    i32 old_base = base_offset;
    const EclStackItem *saved_base = word_at(stack_offset);
    base_offset = saved_base->i;
    stack_offset = old_base;
    return 0;
}

// FUNCTION: TH16 0x4744e0
EclRunContextList *SptInf::lookup_async(i32 id)
{
    for (EclRunContextList *node = &async_list_head; node != NULL; node = node->next)
    {
        if (node->entry->async_id == id)
        {
            return node;
        }
    }
    return NULL;
}

// The original keeps this named restart out of line. call_sub performs
// its context restart directly before checking the first instruction.
// FUNCTION: TH16 0x474890
DECOMP_NOINLINE int SptInf::load_sub_by_name(const char *name)
{
    context.current_context->cur_location.subroutine_index = file_manager->find_sub_by_name(name);
    context.current_context->cur_location.offset_from_first_instruction = 0;
    context.current_context->time = 0.0f;
    return 0;
}

// FUNCTION: TH16 0x473bc0
HARNESS_CALLED i32 SptInf::run_ecl(f32 speed)
{
    i32 is_primary = 1;
    EclRunContextList *node = &async_list_head;
    while (node != NULL)
    {
        EclRunContextList *next = node->next;
        context.current_context = node->entry;
        if (is_primary)
        {
            if (context.current_context->ecl_run(speed) != 0)
            {
                return -1;
            }
            is_primary = 0;
        }
        else if (context.current_context->ecl_run(speed) != 0)
        {
            delete context.current_context;
            if (node->next != NULL)
            {
                node->next->prev = node->prev;
            }
            if (node->prev != NULL)
            {
                node->prev->next = node->next;
            }
            node->next = NULL;
            node->prev = NULL;
            delete node;
        }
        node = next;
    }
    context.current_context = &context.primary_context;
    return 0;
}

// FUNCTION: TH16 0x471da0
HARNESS_CALLED void ecl_log(const char *fmt, ...)
{
}

// This file's copy of sincosmul (ZunAsm.h).
// FUNCTION: TH16 0x474510
static void __fastcall ecl_sincosmul(Float3 *dst, f32 angle, f32 radius)
{
    ZUN_ASM_SINCOSMUL(dst, angle, radius);
}

// The saved frame is a sequence of four untagged stack words, immediately
// below the callee's locals. A root call adds the initial zero word.
struct EclSavedFrame
{
    i32 previous_top;
    EclStackItem return_time;
    i32 return_offset;
    i32 return_subroutine;
};
static_assert(sizeof(EclSavedFrame) == 0x10, "ECL saved frame extent");
static_assert(offsetof(EclSavedFrame, return_time) == 4, "ECL saved time word");
static_assert(offsetof(EclSavedFrame, return_offset) == 8, "ECL saved instruction offset word");
static_assert(offsetof(EclSavedFrame, return_subroutine) == 0xc, "ECL saved subroutine word");

// FUNCTION: TH16 0x471db0
HARNESS_CALLED i32 EclRunContext::call_sub(EclRunContext *dest, i32 start, i32 unused)
{
    EclRawInstr *ins = current_instr();
    i32 name_len = ins->call_name().length;
    register i32 start_index = start;
    i32 old_top = dest->stack.stack_offset;
    // The callee's locals start after the saved frame (four values).
    i32 locals = old_top + sizeof(EclSavedFrame);
    if (old_top == 0)
    {
        locals = sizeof(EclSavedFrame) + sizeof(EclStackItem);
        dest->stack.word_at(old_top)->i = old_top;
        dest->stack.stack_offset += sizeof(EclStackItem);
    }
    // Call arguments follow the variable-length subroutine name. Their type
    // tags are byte-addressed, while the value word is read at a four-byte
    // aligned offset from the instruction's argument area.
    register u8 *arg_base = (u8 *)ins;
    EclStackItem *arg_values = ins->args;
    i32 i = start_index + 1;
    if (i < ins->param_count)
    {
        register EclStackItem *local = dest->stack.word_at(locals);
        register u32 arg_offset = name_len + (start_index + 2) * sizeof(i32);
        do
        {
            const EclCallArg &arg = *reinterpret_cast<const EclCallArg *>(
                arg_base + arg_offset + offsetof(EclRawInstr, args) - offsetof(EclCallArg, value));
            if (arg.type_from == ECL_CALL_FLOAT || arg.type_from == ECL_CALL_GLOBAL_FLOAT)
            {
                f32 value = pop_float_arg_given_value(
                    i, arg_values[arg_offset / sizeof(EclStackItem)].f);
                if (arg.type_to == ECL_CALL_FLOAT)
                {
                    local->f = value;
                }
                else
                {
                    local->i = (i32)value;
                }
            }
            else
            {
                i32 value = pop_int_arg_given_value(
                    i, arg_values[arg_offset / sizeof(EclStackItem)].i);
                if (arg.type_to == ECL_CALL_FLOAT)
                {
                    local->f = (f32)value;
                }
                else
                {
                    local->i = value;
                }
            }
            i++;
            arg_offset += sizeof(EclCallArg);
            local++;
        } while (i < ins->param_count);
    }
    volatile i32 &stack_offset = dest->stack.stack_offset;
    i32 top = stack_offset;
    if (old_top != 0)
    {
        stack_offset -= sizeof(EclStackItem);
        i32 value = dest->stack.word_at(stack_offset)->i;
        stack_offset = old_top;
        dest->stack.word_at(old_top - sizeof(EclStackItem))->i = value;
    }
    else
    {
        stack_offset = sizeof(EclStackItem);
    }
    dest->stack.word_at(stack_offset)->i = top;
    stack_offset += sizeof(EclStackItem);
    // Where to return to.
    if (old_top != 0)
    {
        dest->stack.word_at(dest->stack.stack_offset)->f = time;
        dest->stack.stack_offset += sizeof(EclStackItem);
        dest->stack.word_at(dest->stack.stack_offset)->i = cur_location.offset_from_first_instruction;
        dest->stack.stack_offset += sizeof(EclStackItem);
        dest->stack.word_at(dest->stack.stack_offset)->i = cur_location.subroutine_index;
    }
    else
    {
        dest->stack.word_at(dest->stack.stack_offset)->i = -1;
        dest->stack.stack_offset += sizeof(EclStackItem);
        dest->stack.word_at(dest->stack.stack_offset)->i = -1;
        dest->stack.stack_offset += sizeof(EclStackItem);
        dest->stack.word_at(dest->stack.stack_offset)->i = -1;
    }
    dest->stack.stack_offset += sizeof(EclStackItem);
    const char *name = ins->call_name().text;
    EclRunContext *saved = vm->context.current_context;
    vm->context.current_context = dest;
    SptInf *call_vm = vm;
    call_vm->context.current_context->cur_location.subroutine_index = call_vm->file_manager->find_sub_by_name(name);
    call_vm->context.current_context->cur_location.offset_from_first_instruction = 0;
    call_vm->context.current_context->time = 0.0f;
    if (call_vm->context.current_context->current_instr() == NULL)
    {
        ecl_log(" error : \x96\xa2\x92\xe8\x8b`\x82\xcc\x8a\xd6\x90\x94\x96\xbc %s\n", name);
        cur_location.offset_from_first_instruction = -1;
        cur_location.subroutine_index = -1;
        return -1;
    }
    vm->context.current_context = saved;
    return 0;
}

// FUNCTION: TH16 0x474430
i32 SptInf::create_async(i32 id, i32 start)
{
    EclRunContext *ctx = new EclRunContext;
    EclRunContextList *node = new EclRunContextList;
    ctx->async_id = id;
    ctx->vm = this;
    ctx->time = 0.0f;
    ctx->cur_location.offset_from_first_instruction = -1;
    ctx->cur_location.subroutine_index = -1;
    ctx->difficulty_mask = context.current_context->difficulty_mask;
    node->entry = ctx;
    node->next = NULL;
    node->prev = NULL;
    node->unk_c = NULL;
    EclRunContextList *head = &async_list_head;
    if (head->next != NULL)
    {
        node->next = head->next;
        head->next->prev = node;
    }
    if (head->unk_c != NULL)
    {
        head->unk_c = node;
    }
    head->next = node;
    node->prev = head;
    return context.current_context->call_sub(ctx, start, 0);
}

// Resolve an argument in the interpolation's saved instruction.
static __forceinline f32 *interp_float_destination(EclStack &stack, SptInf *vm, const u8 *offset_cursor, int index)
{
    i32 subroutine;
    memcpy(&subroutine, offset_cursor - offsetof(EclLocation, offset_from_first_instruction), sizeof(subroutine));
    i32 offset;
    memcpy(&offset, offset_cursor, sizeof(offset));
    EclRawInstr *ins = vm->file_manager->subroutines[subroutine].instruction_at(offset);
    if (ins->variable_mask & (1 << index))
    {
        f32 value = ins->args[index].f;
        if (value >= 0.0f)
        {
            return &local_word(stack, (i32)value)->f;
        }
        return vm->get_float_global_ptr((i32)value);
    }
    return NULL;
}

// Instructions below 300; the VM handles the rest (run_over_300). Each
// instruction runs once its time has come; time counts up by speed per
// frame and jumps set it. Case bodies follow ZUN's order in the binary.
// Integer add/sub/mul share one result-push exit. Comparisons, integer logic,
// bit operations and integer negation share another without clearing stack refs.
// Division/remainder, direct pushes and decrement keep separate exits.
// TODO: block placement, stack slots and base/index register order still differ;
// the original float_i loop keeps vm in esi.
// Instruction lengths and jump displacements are both byte offsets.
static __forceinline EclRawInstr *advance_instruction(EclRawInstr *instruction, i32 displacement)
{
    return reinterpret_cast<EclRawInstr *>(reinterpret_cast<u8 *>(instruction) + displacement);
}

// Preserve the popped word for the floating-point result's writeback.
static __forceinline f32 pop_float_word(EclStack &stack, EclStackItem &word)
{
    stack.stack_offset -= sizeof(word);
    const i32 value = stack.word_at(stack.stack_offset)->i;
    stack.stack_offset -= sizeof(word);
    word.i = value;
    const EclStackValueKind tag = stack.entry_at(stack.stack_offset)->type;
    if (tag != ECL_STACK_FLOAT && tag == ECL_STACK_INTEGER)
    {
        return static_cast<f32>(value);
    }
    return word.f;
}

// MULF and DIVF keep separate operand words and write the result over the left one.
static __forceinline f32 pop_float_operand(EclStack &stack, EclStackItem &word)
{
    stack.stack_offset -= sizeof(word);
    const i32 raw = stack.word_at(stack.stack_offset)->i;
    const i32 cursor = stack.stack_offset - sizeof(word);
    stack.stack_offset = cursor;
    word.i = raw;
    const EclStackValueKind tag = stack.entry_at(cursor)->type;
    return tag == ECL_STACK_FLOAT || tag != ECL_STACK_INTEGER ? word.f : static_cast<f32>(raw);
}

struct EclRingParameters
{
    f32 angle;
    f32 minimum;
    f32 maximum;
    f32 scale;
};

// FUNCTION: TH16 0x472030
HARNESS_CALLED i32 EclRunContext::ecl_run(f32 speed)
{
    if (cur_location.offset_from_first_instruction == -1 || cur_location.subroutine_index == -1)
    {
        return -1;
    }
    EclRawInstr *ins = vm->file_manager->subroutines[cur_location.subroutine_index].instruction_at(
        cur_location.offset_from_first_instruction);
    while (time >= (f32)ins->time)
    {
        if (ins->rank_mask & difficulty_mask)
        {
            register i32 true_value = 1;
            i32 stack_result;
            EclStackItem float_word;
            f32 circle_angle;
            f32 polar_range;
            EclRingParameters ring;
            bool polar_is_ring;
            switch ((i16)ins->opcode)
            {
            case ECL_OP_NOP:
                break;
            // Back to the caller saved by call_sub; returning from the
            // outermost frame falls through to delete.
            case ECL_OP_RETURN:
                stack.ecl_return();
                if (stack.stack_offset != 0)
                {
                    cur_location.subroutine_index = stack.pop_raw();
                    cur_location.offset_from_first_instruction = stack.pop_raw();
                    EclStackItem return_time;
                    return_time.i = stack.pop_raw();
                    time = return_time.f;
                    stack.stack_offset = stack.pop_raw();
                    ins = get_subroutine_ptr();
                    if (cur_location.offset_from_first_instruction >= 0)
                    {
                        break;
                    }
                }
            case ECL_OP_DELETE:
                cur_location.offset_from_first_instruction = -1;
                cur_location.subroutine_index = -1;
                return -1;
            case ECL_OP_CALL_ASYNC:
                vm->create_async(-1, 0);
                goto next_instr;
            case ECL_OP_KILL_ALL_ASYNC:
            {
                EclRunContextList *node = vm->async_list_head.next;
                while (node != NULL)
                {
                    EclRunContextList *next = node->next;
                    node->entry->cur_location.offset_from_first_instruction = -1;
                    node->entry->cur_location.subroutine_index = -1;
                    node = next;
                }
                goto next_instr;
            }
            // The id follows the subroutine name.
            case ECL_OP_CALL_ASYNC_ID:
                vm->create_async(
                    pop_int_arg_given_value(1, ins->args[(ins->call_name().length + sizeof(i32)) / sizeof(EclStackItem)].i),
                    1);
                goto next_instr;
            case ECL_OP_KILL_ASYNC:
            {
                EclRunContextList *node = vm->lookup_async(get_int_arg(0));
                if (node != NULL)
                {
                    node->entry->cur_location.offset_from_first_instruction = -1;
                }
                break;
            }
            case ECL_OP_ASYNC_FLAG_SET:
            {
                EclRunContextList *node = vm->lookup_async(get_int_arg(0));
                if (node != NULL)
                {
                    node->entry->async_flags =
                        static_cast<EclAsyncFlags>(node->entry->async_flags | ECL_ASYNC_MARKED);
                }
                break;
            }
            case ECL_OP_ASYNC_FLAG_CLEAR:
            {
                EclRunContextList *node = vm->lookup_async(get_int_arg(0));
                if (node != NULL)
                {
                    node->entry->async_flags =
                        static_cast<EclAsyncFlags>(node->entry->async_flags & ~ECL_ASYNC_MARKED);
                }
                break;
            }
            case ECL_OP_ASYNC_SET_101C:
            {
                EclRunContextList *node = vm->lookup_async(get_int_arg(0));
                if (node != NULL)
                {
                    EclRunContext *ctx = node->entry;
                    ctx->unk_101c = get_int_arg(1);
                }
                break;
            }
            // call: the callee pops the stack arguments itself.
            case ECL_OP_CALL:
                ins->num_stack_refs = 0;
                if (call_sub(this, 0, 0) != 0)
                {
                    cur_location.offset_from_first_instruction = -1;
                    cur_location.subroutine_index = -1;
                    return -1;
                }
                ins = get_subroutine_ptr();
                continue;
            // Pop; jump if nonzero.
            case ECL_OP_JMP_NEQ:
                if (stack.pop_int() != 0)
                {
                    goto jump;
                }
                break;
            // Pop; jump if zero.
            case ECL_OP_JMP_EQ:
                if (stack.pop_int() != 0)
                {
                    break;
                }
            // args: offset, new time.
            case ECL_OP_JMP:
            jump:
                time = ins->args[1].i;
                cur_location.offset_from_first_instruction += ins->args[0].i;
                ins = advance_instruction(ins, ins->args[0].i);
                continue;
            case ECL_OP_WAIT:
                time -= get_int_arg(0);
                break;
            case ECL_OP_WAITF:
                time -= get_float_arg(EclFloatArgIndex{0});
                break;
            case ECL_OP_STACK_ALLOC:
                stack.enter(get_int_arg(0));
                break;
            case ECL_OP_STACK_DEALLOC:
                stack.ecl_return();
                break;
            case ECL_OP_PUSH:
                stack.push_int(pop_int_arg(0));
                goto next_instr;
            case ECL_OP_PUSHF:
                stack.push_float(pop_float_arg(0));
                goto next_instr;
            // set: stores the popped value, then converts it in place.
            case ECL_OP_SET:
            {
                EclStackItem *dst = reinterpret_cast<EclStackItem *>(get_int_arg_ptr(0));
                dst->i = stack.pop_raw();
                stack.stack_offset -= 4;
                EclStackEntry *entry = stack.entry_at(stack.stack_offset);
                if (entry->type == ECL_STACK_FLOAT)
                {
                    dst->i = static_cast<i32>(dst->f);
                }
                goto next_instr;
            }
            case ECL_OP_SETF:
            {
                EclStackItem *dst = reinterpret_cast<EclStackItem *>(get_float_arg_ptr(0));
                stack.stack_offset -= sizeof(EclStackItem);
                dst->i = stack.word_at(stack.stack_offset)->i;
                stack.stack_offset -= sizeof(EclStackItem);
                EclStackEntry *entry = stack.entry_at(stack.stack_offset);
                if (entry->type != ECL_STACK_FLOAT && entry->type == ECL_STACK_INTEGER)
                {
                    dst->f = static_cast<f32>(dst->i);
                }
                goto next_instr;
            }
            // Integer arithmetic.
            case ECL_OP_ADD:
            {
                // Pop the right operand first, then the left. A float-tagged
                // stack entry is converted to int by pop_int().
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a + b;
                goto push_arithmetic_result;
            }
            case ECL_OP_SUB:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a - b;
                goto push_arithmetic_result;
            }
            case ECL_OP_MUL:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a * b;
                goto push_arithmetic_result;
            }
            push_arithmetic_result:
                stack.push_int(stack_result);
                ins->num_stack_refs = 0;
                goto next_instr;
            case ECL_OP_DIV:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack.push_int(a / b);
                ins->num_stack_refs = 0;
                goto next_instr;
            }
            case ECL_OP_MOD:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack.push_int(a % b);
                ins->num_stack_refs = 0;
                goto next_instr;
            }
            // Float arithmetic.
            case ECL_OP_ADDF:
            {
                f32 b = stack.pop_float();
                float_word.f = pop_float_word(stack, float_word) + b;
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_FLOAT;
                stack.stack_offset += sizeof(EclStackItem);
                *stack.word_at(stack.stack_offset) = float_word;
                stack.stack_offset += sizeof(EclStackItem);
                ins->num_stack_refs = 0;
                break;
            }
            case ECL_OP_SUBF:
            {
                f32 b = stack.pop_float();
                float_word.f = pop_float_word(stack, float_word) - b;
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_FLOAT;
                stack.stack_offset += sizeof(EclStackItem);
                *stack.word_at(stack.stack_offset) = float_word;
                stack.stack_offset += sizeof(EclStackItem);
                ins->num_stack_refs = 0;
                break;
            }
            case ECL_OP_MULF:
            {
                EclStackItem right;
                const f32 b = pop_float_operand(stack, right);
                EclStackItem result;
                const f32 a = pop_float_operand(stack, result);
                result.f = a * b;
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_FLOAT;
                stack.stack_offset += sizeof(EclStackItem);
                *stack.word_at(stack.stack_offset) = result;
                stack.stack_offset += sizeof(EclStackItem);
                ins->num_stack_refs = 0;
                goto next_instr;
            }
            case ECL_OP_DIVF:
            {
                EclStackItem right;
                const f32 b = pop_float_operand(stack, right);
                EclStackItem result;
                const f32 a = pop_float_operand(stack, result);
                result.f = a / b;
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_FLOAT;
                stack.stack_offset += sizeof(EclStackItem);
                *stack.word_at(stack.stack_offset) = result;
                stack.stack_offset += sizeof(EclStackItem);
                ins->num_stack_refs = 0;
                goto next_instr;
            }
            // Integer comparisons.
            case ECL_OP_EQ:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a == b;
            }
            push_expression_result:
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_INTEGER;
                stack.stack_offset += sizeof(EclStackItem);
                stack.word_at(stack.stack_offset)->i = stack_result;
                stack.stack_offset += sizeof(EclStackItem);
                goto next_instr;
            case ECL_OP_NEQ:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a != b;
                goto push_expression_result;
            }
            case ECL_OP_LESS:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a < b;
                goto push_expression_result;
            }
            case ECL_OP_LEQ:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a <= b;
                goto push_expression_result;
            }
            case ECL_OP_GREATER:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a > b;
                goto push_expression_result;
            }
            case ECL_OP_GEQ:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a >= b;
                goto push_expression_result;
            }
            case ECL_OP_NOT:
                stack_result = !stack.pop_int();
                goto push_expression_result;
            // Float comparisons.
            case ECL_OP_EQF:
            {
                f32 b = stack.pop_float();
                f32 a = stack.pop_float();
                EclStackItem result;
                result.i = a == b;
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_INTEGER;
                stack.stack_offset += sizeof(EclStackItem);
                stack.word_at(stack.stack_offset)->i = result.i;
                stack.stack_offset += sizeof(EclStackItem);
                goto next_instr;
            }
            case ECL_OP_NEQF:
            {
                f32 b = stack.pop_float();
                f32 a = stack.pop_float();
                EclStackItem result;
                result.i = a != b;
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_INTEGER;
                stack.stack_offset += sizeof(EclStackItem);
                stack.word_at(stack.stack_offset)->i = result.i;
                stack.stack_offset += sizeof(EclStackItem);
                goto next_instr;
            }
            case ECL_OP_LESSF:
            {
                f32 b = stack.pop_float();
                f32 a = stack.pop_float();
                stack_result = a < b;
                goto push_expression_result;
            }
            case ECL_OP_LEQF:
            {
                f32 b = stack.pop_float();
                f32 a = stack.pop_float();
                stack_result = a <= b;
                goto push_expression_result;
            }
            case ECL_OP_GREATERF:
            {
                f32 b = stack.pop_float();
                f32 a = stack.pop_float();
                stack_result = a > b;
                goto push_expression_result;
            }
            case ECL_OP_GEQF:
            {
                f32 b = stack.pop_float();
                f32 a = stack.pop_float();
                stack_result = a >= b;
                goto push_expression_result;
            }
            case ECL_OP_NOTF:
            {
                EclStackItem word;
                word.i = stack.pop_float() == 0.0f;
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_INTEGER;
                stack.stack_offset += sizeof(word);
                *stack.word_at(stack.stack_offset) = word;
                stack.stack_offset += sizeof(word);
                goto next_instr;
            }
            // Logic and bit operations.
            case ECL_OP_OR:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a || b;
                goto push_expression_result;
            }
            case ECL_OP_AND:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a && b;
                goto push_expression_result;
            }
            case ECL_OP_XOR:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a ^ b;
                goto push_expression_result;
            }
            case ECL_OP_BIT_OR:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a | b;
                goto push_expression_result;
            }
            case ECL_OP_BIT_AND:
            {
                i32 b = stack.pop_int();
                i32 a = stack.pop_int();
                stack_result = a & b;
                goto push_expression_result;
            }
            // Negation.
            case ECL_OP_NEG:
            {
                i32 value = stack.pop_int();
                stack_result = -value;
                goto push_expression_result;
            }
            case ECL_OP_NEGF:
            {
                float_word.f = -pop_float_word(stack, float_word);
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_FLOAT;
                stack.stack_offset += sizeof(EclStackItem);
                *stack.word_at(stack.stack_offset) = float_word;
                stack.stack_offset += sizeof(EclStackItem);
                goto next_instr;
            }
            // Decrement a variable, pushing its old value.
            case ECL_OP_DEC:
            {
                i32 value = get_int_arg(0);
                *get_int_arg_ptr(0) = value - 1;
                stack.push_int(value);
                goto next_instr;
            }
            case ECL_OP_STACK_SIN:
            {
                EclStackItem result;
                result.f = (f32)sin(stack.pop_float());
                stack.entry_at(stack.stack_offset)->type = ECL_STACK_FLOAT;
                stack.stack_offset += sizeof(EclStackItem);
                *stack.word_at(stack.stack_offset) = result;
                stack.stack_offset += sizeof(EclStackItem);
                goto next_instr;
            }
            case ECL_OP_STACK_SQRT:
                stack.push_float(sqrtf(stack.pop_float()));
                goto next_instr;
            case ECL_OP_STACK_COS:
            {
                f32 result = (f32)cos(stack.pop_float());
                stack.push_float(result);
                goto next_instr;
            }
            // x, y = radius at angle
            case ECL_OP_MATH_CIRCLE_POS:
            {
                circle_angle = normalize_angle(get_float_arg(EclFloatArgIndex{2}));
                polar_range = get_float_arg(EclFloatArgIndex{3});
                polar_is_ring = false;
                goto write_polar;
            }
            // Squared length, length.
            case ECL_OP_NORM_SQ:
            {
                f32 x = get_float_arg(EclFloatArgIndex{1});
                f32 y = get_float_arg(EclFloatArgIndex{2});
                *get_float_arg_ptr(0) = x * x + y * y;
                break;
            }
            case ECL_OP_NORM:
            {
                f32 x = get_float_arg(EclFloatArgIndex{1});
                f32 y = get_float_arg(EclFloatArgIndex{2});
                *get_float_arg_ptr(0) = sqrtf(x * x + y * y);
                break;
            }
            case ECL_OP_VALID_RAD:
            {
                f32 angle = normalize_angle(get_float_arg(EclFloatArgIndex{0}));
                *get_float_arg_ptr(0) = angle;
                break;
            }
            // Angle from (x1, y1) to (x2, y2).
            case ECL_OP_MATH_ANGLE:
            {
                f32 x1 = get_float_arg(EclFloatArgIndex{1});
                f32 y1 = get_float_arg(EclFloatArgIndex{2});
                f32 x2 = get_float_arg(EclFloatArgIndex{3});
                f32 y2 = get_float_arg(EclFloatArgIndex{4});
                *get_float_arg_ptr(0) = atan2f(y2 - y1, x2 - x1);
                break;
            }
            // Signed difference of two angles, wrapped once.
            case ECL_OP_ANGLE_DIFF:
            {
                f32 a = get_float_arg(EclFloatArgIndex{1});
                f32 b = get_float_arg(EclFloatArgIndex{2});
                f32 diff;
                if (b - a > ZUN_PI)
                {
                    diff = b - (a + ZUN_2PI);
                }
                else if (a - b > ZUN_PI)
                {
                    diff = b - (a - ZUN_2PI);
                }
                else
                {
                    diff = b - a;
                }
                *get_float_arg_ptr(0) = diff;
                break;
            }
            // Rotate (x, y) by an angle.
            case ECL_OP_POINT_ROTATE:
            {
                Float2 point;
                point.x = get_float_arg(EclFloatArgIndex{2});
                point.y = get_float_arg(EclFloatArgIndex{3});
                f32 angle = normalize_angle(get_float_arg(EclFloatArgIndex{4}));
                Float2 basis;
                basis.y = zun_sinf(angle);
                basis.x = zun_cosf(angle);
                f32 x = point.x;
                f32 y = point.y;
                Float2 rotated;
                rotated.y = y * basis.x + x * basis.y;
                rotated.x = x * basis.x - y * basis.y;
                *get_float_arg_ptr(0) = rotated.x;
                *get_float_arg_ptr(1) = rotated.y;
                break;
            }
            // floatTime(slot, var, time, mode, initial, goal): interpolates a
            // float variable from initial to goal.
            case ECL_OP_FLOAT_TIME:
            {
                i32 i = get_int_arg(0);
                float_i_locs[i] = cur_location;
                float_i[i].step();
                float_i[i].end_time = get_int_arg(2);
                float_i[i].method = static_cast<InterpMode>(get_int_arg(3));
                f32 initial = get_float_arg(EclFloatArgIndex{4});
                f32 goal = get_float_arg(EclFloatArgIndex{5});
                float_i[i].initial = initial;
                float_i[i].goal = goal;
                *get_float_arg_ptr(1) = initial;
                float_i[i].bezier_1 = 0.0f;
                float_i[i].bezier_2 = 0.0f;
                float_i[i].reset();
                break;
            }
            // The same with bezier control values.
            case ECL_OP_FLOAT_TIME_BEZIER:
            {
                i32 i = get_int_arg(0);
                float_i_locs[i] = cur_location;
                float_i[i].step();
                float_i[i].end_time = get_int_arg(2);
                float_i[i].method = static_cast<InterpMode>(get_int_arg(3));
                f32 initial = get_float_arg(EclFloatArgIndex{4});
                f32 goal = get_float_arg(EclFloatArgIndex{5});
                float_i[i].initial = initial;
                float_i[i].goal = goal;
                *get_float_arg_ptr(1) = initial;
                f32 bezier_1 = get_float_arg(EclFloatArgIndex{6});
                f32 bezier_2 = get_float_arg(EclFloatArgIndex{7});
                float_i[i].bezier_1 = bezier_1;
                float_i[i].bezier_2 = bezier_2;
                float_i[i].reset();
                break;
            }
            // Random point in a ring.
            case ECL_OP_RAND_RING_POS:
            {
                ring.minimum = get_float_arg(EclFloatArgIndex{2});
                ring.maximum = get_float_arg(EclFloatArgIndex{3});
                ring.angle = g_replay_safe_rng.randf_neg_to(ZUN_PI);
                ring.scale = g_replay_safe_rng.randf_neg_1_to_1();
                polar_range = ring.maximum - ring.minimum;
                polar_is_ring = true;
            }
            write_polar:
                if (polar_is_ring)
                {
                    Float3 pos;
                    const f32 radius = ring.scale * polar_range + ring.minimum;
                    ecl_sincosmul(&pos, ring.angle, radius);
                    *get_float_arg_ptr(0) = pos.x;
                    *get_float_arg_ptr(1) = pos.y;
                }
                else
                {
                    Float3 pos;
                    ecl_sincosmul(&pos, circle_angle, polar_range);
                    *get_float_arg_ptr(0) = pos.x;
                    *get_float_arg_ptr(1) = pos.y;
                }
                break;
            // Debug instructions, empty in release builds.
            case ECL_OP_DEBUG_22:
            case ECL_OP_DEBUG_30:
            case ECL_OP_DEBUG_31:
                break;
            default:
            {
                i32 result = vm->run_over_300();
                if (result == -1)
                {
                    goto step_float_i;
                }
                else if (result == 0)
                {
                    break;
                }
                else if (result == 1)
                {
                    continue;
                }
                break;
            }
            }
            const u8 remaining_refs = ins->num_stack_refs;
            if (remaining_refs)
            {
                stack.stack_offset -= remaining_refs;
            }
        }
    next_instr:
        cur_location.offset_from_first_instruction += ins->total_size;
        ins = advance_instruction(ins, ins->total_size);
    }
    time += speed;
step_float_i:
    InterpFloat *interp = float_i;
    const u8 *context_bytes = reinterpret_cast<const u8 *>(this);
    // In each saved location, the subroutine word precedes the instruction offset.
    const u8 *offset_cursor = context_bytes + offsetof(EclRunContext, float_i_locs) +
                              offsetof(EclLocation, offset_from_first_instruction);
    for (i32 left = 8; left != 0; --left)
    {
        if (interp->end_time != 0)
        {
            SptInf *owner = vm;
            f32 *dst = interp_float_destination(stack, owner, offset_cursor, 1);
            *dst = interp->step();
        }
        offset_cursor += sizeof(EclLocation);
        ++interp;
    }
    return 0;
}
