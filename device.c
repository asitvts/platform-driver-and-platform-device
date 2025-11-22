#include <linux/module.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include "pdata.h"

#define DEVICE_NAME "my_platform_device"




static struct pdata my_pdata={
	.data=36,
};


static void my_dev_release(struct device* dev){
	pr_info("device release\n");
}

static struct platform_device my_platform_device={
	
	.name = DEVICE_NAME,
	.id =-1,
	.dev={
		.platform_data = &my_pdata,
		.release = my_dev_release,
	},
	

};


static int __init my_init(void){

	pr_info("platform device registration\n");
	platform_device_register(&my_platform_device);
	
	return 0;
}


static void __exit my_exit(void){

	pr_info("platform device unregister\n");
	platform_device_unregister(&my_platform_device);
}


MODULE_LICENSE("GPL");
MODULE_AUTHOR("asit");
MODULE_DESCRIPTION("platform device code");


module_init(my_init);
module_exit(my_exit);


