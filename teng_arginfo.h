/* This is a generated file, edit teng.stub.php instead.
 * Stub hash: 3223bf1bd968e63526eeb62a3f26a0a7f8f0c44b */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_teng_init, 0, 0, Teng, MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, template_root, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_teng_release, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, teng, Teng, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_teng_create_data_root, 0, 0, TengFragment, MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, data, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_teng_release_data, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, data, TengFragment, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_teng_add_fragment, 0, 2, TengFragment, MAY_BE_FALSE)
	ZEND_ARG_OBJ_INFO(0, parent, TengFragment, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, data, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_teng_page_string, 0, 2, MAY_BE_STRING|MAY_BE_FALSE)
	ZEND_ARG_OBJ_INFO(0, teng, Teng, 0)
	ZEND_ARG_TYPE_INFO(0, template_path, IS_STRING, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, data, TengFragment, MAY_BE_ARRAY|MAY_BE_NULL, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, options, IS_ARRAY, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_teng_page_string_from_string, 0, 2, MAY_BE_STRING|MAY_BE_FALSE)
	ZEND_ARG_OBJ_INFO(0, teng, Teng, 0)
	ZEND_ARG_TYPE_INFO(0, template_string, IS_STRING, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, data, TengFragment, MAY_BE_ARRAY|MAY_BE_NULL, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, options, IS_ARRAY, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_teng_dict_lookup, 0, 2, MAY_BE_STRING|MAY_BE_FALSE)
	ZEND_ARG_OBJ_INFO(0, teng, Teng, 0)
	ZEND_ARG_TYPE_INFO(0, key, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, dict, IS_STRING, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, lang, IS_STRING, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, config, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_teng_list_content_types, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(teng_init);
ZEND_FUNCTION(teng_release);
ZEND_FUNCTION(teng_create_data_root);
ZEND_FUNCTION(teng_release_data);
ZEND_FUNCTION(teng_add_fragment);
ZEND_FUNCTION(teng_page_string);
ZEND_FUNCTION(teng_page_string_from_string);
ZEND_FUNCTION(teng_dict_lookup);
ZEND_FUNCTION(teng_list_content_types);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(teng_init, arginfo_teng_init)
	ZEND_FE(teng_release, arginfo_teng_release)
	ZEND_FE(teng_create_data_root, arginfo_teng_create_data_root)
	ZEND_FE(teng_release_data, arginfo_teng_release_data)
	ZEND_FE(teng_add_fragment, arginfo_teng_add_fragment)
	ZEND_FE(teng_page_string, arginfo_teng_page_string)
	ZEND_FE(teng_page_string_from_string, arginfo_teng_page_string_from_string)
	ZEND_FE(teng_dict_lookup, arginfo_teng_dict_lookup)
	ZEND_FE(teng_list_content_types, arginfo_teng_list_content_types)
	ZEND_FE_END
};

static zend_class_entry *register_class_Teng(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "Teng", NULL);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	return class_entry;
}

static zend_class_entry *register_class_TengFragment(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "TengFragment", NULL);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	return class_entry;
}
