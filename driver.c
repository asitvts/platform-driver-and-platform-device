#include <linux/module.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include "pdata.h"



#define DEVICE_NAME "my_platform_device"



static int my_probe(struct platform_device* pdev){
	
	pr_info("probe function for driver called\n");
	
	pr_info("probe has been called on %s\n", pdev->name);
	
	struct pdata* pdata = (struct pdata*)pdev->dev.platform_data;
	
	if(pdata){
		pr_info("value of data is %d\n", pdata->data);
	}
	else{
		pr_info("no data available, in platform device\n");
	}
	
	
	return 0;
}

static int my_remove(struct platform_device* pdev){
	pr_info("driver reomve called\n");
	return 0;
}

static struct platform_driver my_platform_driver={
	.probe=my_probe,
	.remove=my_remove,
	.driver={
		.name = DEVICE_NAME,
	},
};

static int __init my_init(void){
	
	pr_info("registering platform driver\n");
	platform_driver_register(&my_platform_driver);
	pr_info("registered platform driver\n");
	
	return 0;
}


static void __exit my_exit(void){
	
	pr_info("unregistering platform driver\n");
	platform_driver_unregister(&my_platform_driver);
	pr_info("unregistered platform driver\n");
}


MODULE_LICENSE("GPL");
MODULE_AUTHOR("asit");
MODULE_DESCRIPTION("platform driver code");


module_init(my_init);
module_exit(my_exit);


