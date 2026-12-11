// rea decompile_all
// name: FUN_0050061c
// address: 0x50061c
// body: available
// range: 0x50061c-0x500ad0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x500649 (push 0x500ad1 followed by fs-segment stack chaining); handler 0x500ad1 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050061c(int *param_1,char param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  char local_5;
  
  puStack_5c = (undefined1 *)((int)register0x00000010 + -4);
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  puStack_60 = &LAB_00500ad1;
  uStack_64 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_64;
  iVar6 = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_c = param_3;
  local_5 = param_2;
  FUN_005021ac(param_1,&local_38);
  local_24 = (**(code **)(*param_1 + 0x98))();
  if ((local_24 < 1) || (FUN_0045a1b0(param_1,&local_3c), local_3c == 0)) {
    iVar3 = 0;
  }
  else {
    iVar3 = 1;
  }
  local_2c = (int)((longlong)iVar3 * (longlong)param_1[0x5d]);
  iVar3 = FUN_00500fbc(param_1,(int)((ulonglong)((longlong)iVar3 * (longlong)param_1[0x5d]) >> 0x20)
                      );
  if (*(char *)((int)param_1 + 0x1ca) == '\x02') {
    if (*(short *)((int)param_1 + 0x122) == 0) {
      local_1c = 0;
      local_20 = 0x10;
    }
    else {
      local_1c = 0x10;
      local_20 = 0;
    }
  }
  else {
    local_1c = 0;
    local_20 = 0;
  }
  cVar2 = *(char *)((int)param_1 + 0x173);
  if (cVar2 == '\0') {
    uVar5 = (((((param_1[0x12] - local_1c) - local_20) - local_38) - local_24) - local_2c) +
            iVar3 * -2;
    local_10 = param_1[0x13] - local_34 >> 1;
    if (local_10 < 0) {
      local_10 = local_10 + (uint)((param_1[0x13] - local_34 & 1U) != 0);
    }
    local_18 = local_10 + local_34;
    cVar2 = *(char *)((int)param_1 + 0x1c9);
    iVar4 = (int)uVar5 >> 1;
    if (cVar2 == '\0') {
      cVar2 = (char)param_1[0x78];
      if (cVar2 == '\0') {
        iVar6 = local_24 + iVar3 + local_2c;
      }
      else if (cVar2 == '\x01') {
        if (local_24 == 0) {
          iVar6 = iVar3;
        }
        else {
          iVar6 = (((param_1[0x12] - iVar3) - local_38) - local_1c) - local_20;
        }
      }
      else if (cVar2 == '\x02') {
        if (local_24 == 0) {
          iVar6 = param_1[0x12] - local_38 >> 1;
          if (iVar6 < 0) {
            iVar6 = iVar6 + (uint)((param_1[0x12] - local_38 & 1U) != 0);
          }
        }
        else {
          if (iVar4 < 0) {
            iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
          }
          iVar6 = iVar4 + local_24 + local_2c;
        }
      }
      local_14 = local_38 + iVar6;
    }
    else if (cVar2 == '\x01') {
      local_14 = ((param_1[0x12] - local_1c) - local_20) - iVar3;
      iVar6 = local_14 - local_38;
    }
    else if (cVar2 == '\x02') {
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((uVar5 & 1) != 0);
      }
      iVar6 = iVar4 + iVar3 + local_24 + local_2c;
      local_14 = local_38 + iVar6;
    }
  }
  else if (cVar2 == '\x01') {
    local_10 = param_1[0x13] - local_34 >> 1;
    if (local_10 < 0) {
      local_10 = local_10 + (uint)((param_1[0x13] - local_34 & 1U) != 0);
    }
    local_18 = local_10 + local_34;
    cVar2 = *(char *)((int)param_1 + 0x1c9);
    if (cVar2 == '\0') {
      local_14 = iVar3 + local_38;
      iVar6 = iVar3;
    }
    else if (cVar2 == '\x01') {
      cVar2 = (char)param_1[0x78];
      if (cVar2 == '\0') {
        if (local_24 == 0) {
          iVar6 = (((param_1[0x12] - iVar3) - local_38) - local_1c) - local_20;
        }
        else {
          iVar6 = iVar3;
        }
      }
      else if (cVar2 == '\x01') {
        iVar6 = (((((param_1[0x12] - iVar3) - local_24) - local_2c) - local_38) - local_1c) -
                local_20;
      }
      else if (cVar2 == '\x02') {
        if (local_24 == 0) {
          iVar6 = (((param_1[0x12] - iVar3) - local_38) - local_1c) - local_20;
        }
        else {
          uVar5 = (((((param_1[0x12] - iVar3) - local_24) - local_2c) - local_38) - local_1c) -
                  local_20;
          iVar6 = (int)uVar5 >> 1;
          if (iVar6 < 0) {
            iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
          }
        }
      }
      local_14 = ((((param_1[0x12] - local_1c) - local_20) - local_24) - local_2c) - iVar3;
    }
    else if (cVar2 == '\x02') {
      uVar5 = ((((param_1[0x12] - local_1c) - local_20) - local_24) - local_2c) - local_38;
      iVar6 = (int)uVar5 >> 1;
      if (iVar6 < 0) {
        iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
      }
      iVar6 = (iVar6 - iVar3) + iVar3;
      local_14 = iVar6 + local_38;
    }
  }
  else if (cVar2 == '\x02') {
    local_28 = (**(code **)(*param_1 + 0x9c))();
    if ((local_28 < 1) || (FUN_0045a1b0(param_1,&local_40), local_40 == 0)) {
      iVar6 = 0;
    }
    else {
      iVar6 = 1;
    }
    uVar5 = ((param_1[0x13] - local_28) - iVar6 * param_1[0x5d]) - local_34;
    local_30 = (int)uVar5 >> 1;
    if (local_30 < 0) {
      local_30 = local_30 + (uint)((uVar5 & 1) != 0);
    }
    local_30 = local_30 - iVar3;
    uVar5 = ((param_1[0x12] - local_38) - local_1c) - local_20;
    iVar6 = (int)uVar5 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
    }
    if ((local_28 < 1) || (FUN_0045a1b0(param_1,&local_44), local_44 == 0)) {
      iVar4 = 0;
    }
    else {
      iVar4 = 1;
    }
    local_10 = iVar4 * param_1[0x5d] + local_30 + iVar3 + local_28;
    local_18 = (param_1[0x13] - local_30) - iVar3;
    local_14 = ((param_1[0x12] - iVar6) - local_1c) - local_20;
  }
  else if (cVar2 == '\x03') {
    local_28 = (**(code **)(*param_1 + 0x9c))();
    if ((local_28 < 1) || (FUN_0045a1b0(param_1,&local_48), local_48 == 0)) {
      iVar6 = 0;
    }
    else {
      iVar6 = 1;
    }
    uVar5 = ((param_1[0x13] - local_28) - iVar6 * param_1[0x5d]) - local_34;
    local_30 = (int)uVar5 >> 1;
    if (local_30 < 0) {
      local_30 = local_30 + (uint)((uVar5 & 1) != 0);
    }
    local_30 = local_30 - iVar3;
    uVar5 = ((param_1[0x12] - local_38) - local_1c) - local_20;
    iVar6 = (int)uVar5 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
    }
    local_10 = local_30 + iVar3;
    local_14 = ((param_1[0x12] - iVar6) - local_1c) - local_20;
    if ((local_28 < 1) || (FUN_0045a1b0(param_1,&local_4c), local_4c == 0)) {
      iVar4 = 0;
    }
    else {
      iVar4 = 1;
    }
    local_18 = (((param_1[0x13] - local_30) - iVar3) - local_28) - iVar4 * param_1[0x5d];
  }
  iVar3 = param_1[0x6f];
  FUN_00407b64(iVar3 + iVar6,local_10 + iVar3,local_14 + iVar3,local_c,local_18 + iVar3);
  if (((local_5 != '\0') && (iVar6 = (**(code **)(*param_1 + 0xa4))(), iVar6 == 2)) &&
     ((cVar2 = FUN_0056e41c(param_1[0x66],0), cVar2 == '\0' ||
      ((iVar6 = FUN_0056d940(param_1[0x66]), iVar6 != 0 &&
       (iVar6 = FUN_0056d940(param_1[0x66]), *(char *)(*(int *)(iVar6 + 0xbc) + 5) != '\0')))))) {
    FUN_00407c24(local_c,1,1);
  }
  puVar1 = puStack_5c;
  *in_FS_OFFSET = uStack_64;
  puStack_5c = &LAB_00500ad8;
  puStack_60 = (undefined1 *)0x500ad0;
  FUN_00405300(&local_4c,5,puVar1);
  return;
}

