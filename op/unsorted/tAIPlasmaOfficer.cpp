#include "unsorted/tAIPlasmaOfficer.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;

struct c_005138bf_Helper
{
	float fn_00429220(int param_1, int param_2, float param_3);
};

struct c_005135af_Member96
{
	virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
	virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
	virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
	virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
	virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
	virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
	virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
	virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
	virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
	virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
	virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
	virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
	virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
	virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
	virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
	virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
	virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
	virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
	virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
	virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
	virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
	virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92();
	virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96();
	virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100();
	virtual void v101();
	virtual int v102(bool *param_1);
};

struct c_005135af_Weapon
{
	virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
	virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
	virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
	virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
	virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
	virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
	virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
	virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
	virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
	virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
	virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
	virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
	virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
	virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
	virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
	virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
	virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
	virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
	virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
	virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
	virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
	virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92();
	virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96();
	virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100();
	virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
	virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
	virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112();
	virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116();
	virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
	virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
	virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128();
	virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132();
	virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136();
	virtual int v137();
};

// FUNCTION: STARFLEETOP 0x005135af
int tAIPlasmaOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(field_0x30);
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (!target)
		return 0;

	if (((tEntityShip *)target)->fn_00419c87() &&
		((tEntityShip *)ship)->field_874 != 1 &&
		!((tEntityShip *)ship)->fn_00419c87())
		return 0;

	int res = tAIWeaponOfficer::vfunction6_for_tAIOfficer(param_1, param_2, param_3);
	double limit = (vfunction7_for_tAIOfficer() == 0) ? 0.1 : 0.02;
	if (res == 0)
	{
		fn_0090be9c_type *p90be9c = g_0090be9c;
		if ((double)p90be9c->vfunction7() / (double)p90be9c->field_20 < limit)
		{
			c_005135af_Member96 *member96 = (c_005135af_Member96 *)((tShipSystems *)target->field_0xad4)->vfunction96();
			bool flag;
			if (member96 && !member96->v102(&flag))
				return 0;
			if (fField10 && !fField10->fn_00525270(fShipID))
				return 0;
			int dummy;
			if (fField10 && !fField10->fn_005259b2(fShipID, field_0x30, 0, &dummy, 0))
				return 0;
			if (gObject_0096eca8.fn_0052944d(0.0f, param_1) > 60.0)
				return 0;
			for (int i = 0; i < fNumEntries; i++)
			{
				if (!((c_005135af_Weapon *)fEntries[i].fWeapon)->v137())
					return 0;
			}
		}
	}
	return res;
}

// FUNCTION: STARFLEETOP 0x00513712
void tAIPlasmaOfficer::vfunction2_for_tAIOfficer(int *param_1, int param_2)
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_0042496f(fShipID);
	if (ship && !((tShipSystems *)ship->field_0xad4)->vfunction143() && target && target->vfunction59() <= -1)
	{
		float power = fn_00524109();
		vfunction3_for_tPriorityPowerRequest(param_1, param_2, power);
	}
}

// FUNCTION: STARFLEETOP 0x00513782
void tAIPlasmaOfficer::vfunction12(int *param_1, int param_2)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
	{
		fEntries[i].field_0xc = (int8u)fEntries[i].field_0x8;
		obj->field_0x13[i] = fEntries[i].field_0x8;
	}
}

// FUNCTION: STARFLEETOP 0x005137c5
float tAIPlasmaOfficer::vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3)
{
	if (param_2 == -1)
		return param_3;

	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
	{
		char count = fEntries[i].fWeapon->vfunction106();
		int n = 0;
		float f1 = field_0x128[fEntries[i].field_0x8].field_0x4;
		float f2 = field_0x128[fEntries[i].field_0x8].field_0x8;
		while (n < count && param_3 > 0.0f)
		{
			float cost = (fEntries[i].fWeapon->vfunction135(n) == 0.0f) ? f2 : f1;
			if (cost > param_3)
				break;
			param_3 -= cost;
			n++;
		}
		obj->field_0x24[i] = (n > 0) ? (float)(n / count) : 0.0f;
	}
	return param_3;
}

// FUNCTION: STARFLEETOP 0x005138bf
float tAIPlasmaOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3)
{
	if (field_0x30 < 0)
		return 0.0f;

	float result = 0.0f;
	tObject_005142b3_entry *entry = param_3;
	if (gObject_0096eca8.fn_00528fd1(400.0f, fShipID, field_0x30, entry->field_0x10, (float *)&param_3))
	{
		result = ((c_005138bf_Helper *)param_2)->fn_00429220(
			fEntries[param_1].fIndex, entry->field_0x0, *(float *)&param_3);
		if (result / ((float *)((char *)this + 0x400))[param_1] < 0.5f)
			return 0.0f;
	}
	return result;
}
