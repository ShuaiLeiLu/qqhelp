// rea decompile_all
// name: FUN_00421204
// address: 0x421204
// body: available
// range: 0x421204-0x42130e inclusive
// range: 0x421316-0x42139c inclusive
// range: 0x4213a4-0x42148c inclusive
// range: 0x421494-0x42152e inclusive
// range: 0x421536-0x4215e4 inclusive
// range: 0x4215ec-0x421620 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4212af (push 0x42130f followed by fs-segment stack chaining); handler 0x42130f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x421354 (push 0x42139d followed by fs-segment stack chaining); handler 0x42139d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x421431 (push 0x42148d followed by fs-segment stack chaining); handler 0x42148d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x4214e4 (push 0x42152f followed by fs-segment stack chaining); handler 0x42152f lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x421589 (push 0x4215e5 followed by fs-segment stack chaining); handler 0x4215e5 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_00421204(ushort *param_1,ushort *param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  char cVar3;
  undefined1 uVar4;
  undefined3 uVar6;
  uint uVar5;
  undefined4 unaff_ESI;
  undefined2 uVar7;
  int *in_FS_OFFSET;
  int iStackY_48;
  undefined1 *puStackY_44;
  undefined1 *puVar8;
  undefined1 *puVar9;
  _union_2683 local_2c;
  int *local_1c;
  int *local_18;
  ushort local_12;
  ushort local_10;
  undefined1 local_d;
  int local_c;
  undefined4 local_8;
  
  puVar8 = (undefined1 *)((int)register0x00000010 + -4);
  puVar9 = (undefined1 *)((int)register0x00000010 + -4);
  local_d = 1;
  uVar1 = *param_1;
  uVar7 = (undefined2)((uint)unaff_ESI >> 0x10);
  uVar5 = CONCAT22(uVar7,uVar1) & 0xffff0fff;
  local_c = param_3;
  local_8 = param_2;
  if ((ushort)uVar5 < 0x10f) {
    uVar6 = (undefined3)(uVar5 >> 8);
    if (uVar1 == 0) {
      local_d = FUN_00420e44(CONCAT31(uVar6,1),0);
    }
    else if (uVar1 == 1) {
      local_d = FUN_00420e58(CONCAT31(uVar6,2),0,param_3);
    }
    else {
      cVar3 = FUN_0042368c(*param_2,&local_1c);
      if (cVar3 == '\0') {
        FUN_0041ac98();
      }
      else {
        cVar3 = (**(code **)(*local_1c + 4))(local_1c,param_1,0xb);
        if (cVar3 == '\0') {
          VariantInit((VARIANTARG *)&local_2c.n2);
          puStackY_44 = (undefined1 *)*in_FS_OFFSET;
          *in_FS_OFFSET = (int)&puStackY_44;
          iStackY_48 = 0x421365;
          FUN_0041bdc0(&local_2c,local_8,*param_1);
          if ((local_2c.n2.vt & 0xfff) != *param_1) {
            iStackY_48 = 0x421377;
            FUN_0041aba8();
          }
          iStackY_48 = 0x421384;
          local_d = FUN_00421078(param_1,&local_2c,local_c);
          *in_FS_OFFSET = (int)puStackY_44;
          uVar4 = FUN_0041b434(&local_2c,puStackY_44,puVar8);
          return uVar4;
        }
        if (*param_1 != local_10) {
          VariantInit((VARIANTARG *)&local_2c.n2);
          puVar8 = &LAB_0042130f;
          puStackY_44 = (undefined1 *)*in_FS_OFFSET;
          *in_FS_OFFSET = (int)&puStackY_44;
          iStackY_48 = 0x4212c0;
          FUN_0041bdc0(&local_2c,param_1,local_10);
          if ((local_2c.n2.vt & 0xfff) != local_10) {
            iStackY_48 = 0x4212d3;
            FUN_0041aba8();
          }
          iStackY_48 = local_c;
          uVar5 = (**(code **)(*local_1c + 0x34))(local_1c,&local_2c,local_8);
          local_d = (&DAT_007761ac)[(uVar5 & 0x7f) + local_c * 2];
          *in_FS_OFFSET = iStackY_48;
          puStackY_44 = (undefined1 *)0x42130e;
          uVar4 = FUN_0041b434(&local_2c,iStackY_48,puVar8);
          return uVar4;
        }
        uVar5 = (**(code **)(*local_1c + 0x34))(local_1c,param_1,local_8);
        local_d = (&DAT_007761ac)[(uVar5 & 0x7f) + local_c * 2];
      }
    }
  }
  else if (*param_2 == 0) {
    local_d = FUN_00420e44(0,1);
  }
  else if (*param_2 == 1) {
    local_d = FUN_00420e58(0,2,param_3);
  }
  else {
    cVar3 = FUN_0042368c(CONCAT22(uVar7,uVar1),&local_18);
    if (cVar3 == '\0') {
      FUN_0041ac98();
    }
    else {
      cVar3 = (**(code **)(*local_18 + 8))(local_18,local_8,0xb);
      if (cVar3 == '\0') {
        if ((*local_8 & 0xfff) < 0x10f) {
          VariantInit((VARIANTARG *)&local_2c.n2);
          puStackY_44 = (undefined1 *)*in_FS_OFFSET;
          *in_FS_OFFSET = (int)&puStackY_44;
          iStackY_48 = 0x4214f7;
          FUN_0041bdc0(&local_2c,param_1,*local_8);
          if (*local_8 != local_2c.n2.vt) {
            iStackY_48 = 0x421508;
            FUN_0041aba8();
          }
          iStackY_48 = 0x421516;
          local_d = FUN_00421078(&local_2c,local_8,local_c);
          *in_FS_OFFSET = (int)puStackY_44;
          uVar4 = FUN_0041b434(&local_2c,puStackY_44,puVar9);
          return uVar4;
        }
        cVar3 = FUN_0042368c(*local_8,&local_1c);
        if (cVar3 == '\0') {
          FUN_0041ac98();
        }
        else {
          cVar3 = (**(code **)(*local_1c + 4))(local_1c,param_1,0xb);
          if (cVar3 == '\0') {
            FUN_0041ac98();
          }
          else {
            if (*param_1 != local_10) {
              puStackY_44 = (undefined1 *)0x42157e;
              VariantInit((VARIANTARG *)&local_2c.n2);
              puStackY_44 = &LAB_004215e5;
              iStackY_48 = *in_FS_OFFSET;
              *in_FS_OFFSET = (int)&iStackY_48;
              FUN_0041bdc0(&local_2c,param_1,local_10);
              if (local_2c.n2.vt != local_10) {
                FUN_0041aba8();
              }
              iVar2 = local_c;
              uVar5 = (**(code **)(*local_1c + 0x34))(local_1c,&local_2c,local_8);
              puVar8 = puStackY_44;
              local_d = (&DAT_007761ac)[(uVar5 & 0x7f) + local_c * 2];
              *in_FS_OFFSET = iVar2;
              puStackY_44 = (undefined1 *)0x421618;
              iStackY_48 = 0x4215e4;
              uVar4 = FUN_0041b434(&local_2c,iVar2,puVar8);
              return uVar4;
            }
            puStackY_44 = (undefined1 *)0x4215fd;
            uVar5 = (**(code **)(*local_1c + 0x34))(local_1c,param_1,local_8);
            local_d = (&DAT_007761ac)[(uVar5 & 0x7f) + local_c * 2];
          }
        }
      }
      else {
        if (*local_8 != local_12) {
          VariantInit((VARIANTARG *)&local_2c.n2);
          puVar8 = &LAB_0042148d;
          puStackY_44 = (undefined1 *)*in_FS_OFFSET;
          *in_FS_OFFSET = (int)&puStackY_44;
          iStackY_48 = 0x421443;
          FUN_0041bdc0(&local_2c,local_8,local_12);
          if (local_2c.n2.vt != local_12) {
            iStackY_48 = 0x421452;
            FUN_0041aba8();
          }
          iStackY_48 = local_c;
          uVar5 = (**(code **)(*local_18 + 0x34))(local_18,param_1,&local_2c);
          local_d = (&DAT_007761ac)[(uVar5 & 0x7f) + local_c * 2];
          *in_FS_OFFSET = iStackY_48;
          puStackY_44 = (undefined1 *)0x42148c;
          uVar4 = FUN_0041b434(&local_2c,iStackY_48,puVar8);
          return uVar4;
        }
        uVar5 = (**(code **)(*local_18 + 0x34))(local_18,param_1,local_8);
        local_d = (&DAT_007761ac)[(uVar5 & 0x7f) + local_c * 2];
      }
    }
  }
  return local_d;
}

