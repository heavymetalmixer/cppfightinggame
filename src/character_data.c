#include "character_data.h"


void testing_resizable_array(void)
{
    hdsa_Error error_struct;
    error_struct.code = HDSA_ERROR_SUCCESS;

    hdsa_Allocator_Result alloc_result;
    alloc_result.error = &error_struct;

    hdsa_Dynamic_Array_Result dyn_result;
    dyn_result.error = &error_struct;

    {
        hdsa_Allocator_Virtual vir;
        hdsa_allocator_virtual_init_static(&vir, 1, 1, &alloc_result);

        Hitbox_Group group = { 0 };

        if (!hdsa_dynamic_array_init(&group.hitboxes, &vir, 1, (ptrdiff_t)sizeof(Hitbox), (ptrdiff_t)_Alignof(Hitbox), &error_struct))
        {
            puts(error_struct.description);
            exit(1);
        }

        // Hitbox test_hitbox = { .top = 0, .left = 0, .width = 200, .height = 400 };
        // hdsa_dynamic_array_push(&group.hitboxes, (void*)&test_hitbox, &dyn_result);
        hdsa_dynamic_array_push(&group.hitboxes, (void*)&((Hitbox){ .top = 0, .left = 0, .bottom = 200, .right = 400 }), &dyn_result);

        Hitbox test_hitbox = *(Hitbox*)hdsa_dynamic_array_object_at(&group.hitboxes, 0);
        printf("The test_hitbox parameters are:\ntop: %d\nleft: %d\nbottom: %d\nright: %d\n\n\n", test_hitbox.top, test_hitbox.left, test_hitbox.bottom, test_hitbox.right);

        HDSA_BASIC_ASSERT((hdsa_dynamic_array_size(&group.hitboxes) == 1), "The size of the hitboxes array isn't 1.\n");
    }
}
