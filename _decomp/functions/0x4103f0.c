// rea decompile_all
// name: FUN_004103f0
// address: 0x4103f0
// body: available
// range: 0x4103f0-0x4104d6 inclusive
// range: 0x410550-0x410b95 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x410412 (push 0x410b96 followed by fs-segment stack chaining); handler 0x410b96 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004103f0(byte *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  byte bVar4;
  ushort uVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar6;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 local_30;
  undefined4 local_2c;
  byte *local_28;
  byte local_24;
  char local_23;
  byte local_22;
  undefined1 local_21;
  undefined2 local_20;
  short local_1e;
  short local_1c;
  ushort local_1a;
  undefined1 local_17;
  undefined2 local_16;
  ushort local_14;
  ushort local_12;
  int local_10;
  byte local_9;
  undefined4 local_8;
  
  puStack_40 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = 0;
  local_2c = 0;
  puStack_44 = &LAB_00410b96;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  puVar6 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_1;
  if ((param_1 != (byte *)0x0) &&
     (puVar6 = (undefined1 *)((int)register0x00000010 + -4), *(int *)(param_4 + -0x108) < 2)) {
    *(int *)(param_4 + -0x108) = *(int *)(param_4 + -0x108) + 1;
    local_22 = 0x20;
    local_17 = 0;
    local_21 = 0;
    local_23 = '\0';
    while (*local_8 != 0) {
      local_9 = *local_8;
      if ((*(byte *)((int)&DAT_00775858 + ((int)(uint)local_9 >> 3)) >> (local_9 & 7) & 1) == 0) {
        local_8 = (byte *)FUN_00413120(local_8);
        bVar4 = local_9;
        if ((byte)(local_9 + 0x9f) < 0x1a) {
          bVar4 = local_9 - 0x20;
        }
        if ((byte)(bVar4 + 0xbf) < 0x1a) {
          if ((bVar4 == 0x4d) && (local_22 == 0x48)) {
            bVar4 = 0x4e;
          }
          local_22 = bVar4;
          bVar4 = local_22;
        }
        switch(bVar4) {
        case 0x22:
        case 0x27:
          local_28 = local_8;
          while ((*local_8 != 0 && (*local_8 != local_9))) {
            if ((*(byte *)((int)&DAT_00775858 + ((int)(uint)*local_8 >> 3)) >> (*local_8 & 7) & 1)
                == 0) {
              local_8 = local_8 + 1;
            }
            else {
              local_8 = (byte *)FUN_00413120(local_8);
            }
          }
          FUN_00410024(local_28,(int)local_8 - (int)local_28);
          if (*local_8 != 0) {
            local_8 = local_8 + 1;
          }
          break;
        default:
          FUN_00410024(&local_9,1);
          break;
        case 0x2f:
          if (DAT_0078a8b1 != '\0') {
            FUN_00410024(&DAT_0078a8b1,1);
          }
          break;
        case 0x3a:
          if (DAT_0078a8bc != '\0') {
            FUN_00410024(&DAT_0078a8bc,1);
          }
          break;
        case 0x41:
          FUN_0041013c();
          local_28 = local_8 + -1;
          iVar3 = FUN_0040df0c(local_28,s_AM_PM_00410ba4,5);
          if (iVar3 == 0) {
            if (0xb < local_1a) {
              local_28 = local_28 + 3;
            }
            FUN_00410024(local_28,2);
            local_8 = local_8 + 4;
            local_23 = '\x01';
          }
          else {
            iVar3 = FUN_0040df0c(local_28,&PTR_LAB_00410bac,3);
            if (iVar3 == 0) {
              if (0xb < local_1a) {
                local_28 = local_28 + 2;
              }
              FUN_00410024(local_28,1);
              local_8 = local_8 + 2;
              local_23 = '\x01';
            }
            else {
              iVar3 = FUN_0040df0c(local_28,&DAT_00410bb0,4);
              if (iVar3 == 0) {
                if (local_1a < 0xc) {
                  FUN_00410068(DAT_0078a8c0);
                }
                else {
                  FUN_00410068(DAT_0078a8c4);
                }
                local_8 = local_8 + 3;
                local_23 = '\x01';
              }
              else {
                iVar3 = FUN_0040df0c(local_28,&DAT_00410bb8,4);
                if (iVar3 == 0) {
                  FUN_00410104();
                  uVar2 = FUN_0040ff38();
                  FUN_00410068(*(undefined4 *)(&DAT_0078a948 + (uVar2 & 0xffff) * 4));
                  local_8 = local_8 + 3;
                }
                else {
                  iVar3 = FUN_0040df0c(local_28,&DAT_00410bc0,3);
                  if (iVar3 == 0) {
                    FUN_00410104();
                    uVar2 = FUN_0040ff38();
                    FUN_00410068(*(undefined4 *)(&DAT_0078a92c + (uVar2 & 0xffff) * 4));
                    local_8 = local_8 + 2;
                  }
                  else {
                    FUN_00410024(&local_9,1);
                  }
                }
              }
            }
          }
          break;
        case 0x43:
          FUN_004100d4();
          FUN_004103f0(DAT_0078a8b4);
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0041013c();
          if (((local_1a != 0) || (local_1c != 0)) || (local_1e != 0)) {
            FUN_00410024(&DAT_00410bc4,1,puVar6);
            FUN_004103f0(DAT_0078a8cc);
          }
          break;
        case 0x44:
          FUN_004100d4();
          if (local_10 - 1U < 2) {
            puVar6 = (undefined1 *)((int)register0x00000010 + -4);
            FUN_00410104();
            FUN_00410088(local_16,local_10,puVar6,param_4);
          }
          else if (local_10 == 3) {
            uVar2 = FUN_0040ff38();
            FUN_00410068(*(undefined4 *)(&DAT_0078a92c + (uVar2 & 0xffff) * 4));
          }
          else if (local_10 == 4) {
            uVar2 = FUN_0040ff38();
            FUN_00410068(*(undefined4 *)(&DAT_0078a948 + (uVar2 & 0xffff) * 4));
          }
          else if (local_10 == 5) {
            FUN_004103f0(DAT_0078a8b4);
          }
          else {
            FUN_004103f0(DAT_0078a8b8);
          }
          break;
        case 0x45:
          FUN_004100d4();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_00410104();
          FUN_004102e8(local_10,&local_30,puVar6,(int)register0x00000010 + -4,param_4);
          FUN_00410068(local_30);
          break;
        case 0x47:
          FUN_004100d4();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_00410104();
          FUN_0041017c(local_10,&local_2c,puVar6,(int)register0x00000010 + -4,param_4);
          FUN_00410068(local_2c);
          break;
        case 0x48:
          FUN_004100d4();
          FUN_0041013c();
          local_24 = 0;
          local_28 = local_8;
          while (*local_28 != 0) {
            if ((*(byte *)((int)&DAT_00775858 + ((int)(uint)*local_28 >> 3)) >> (*local_28 & 7) & 1)
                == 0) {
              bVar4 = *local_28;
              if (bVar4 < 0x49) {
                if (bVar4 == 0x48) break;
                if ((bVar4 == 0x22) || (bVar4 == 0x27)) {
                  local_24 = local_24 ^ 1;
                }
                else if (bVar4 == 0x41) goto LAB_00410778;
              }
              else if (bVar4 == 0x61) {
LAB_00410778:
                if (local_24 == 0) {
                  iVar3 = FUN_0040df0c(local_28,s_AM_PM_00410ba4,5);
                  if (((iVar3 == 0) ||
                      (iVar3 = FUN_0040df0c(local_28,&PTR_LAB_00410bac,3), iVar3 == 0)) ||
                     (iVar3 = FUN_0040df0c(local_28,&DAT_00410bb0,4), iVar3 == 0)) {
                    local_23 = '\x01';
                  }
                  break;
                }
              }
              else if (bVar4 == 0x68) break;
              local_28 = local_28 + 1;
            }
            else {
              local_28 = (byte *)FUN_00413120(local_28);
            }
          }
          uVar5 = local_1a;
          if (local_23 != '\0') {
            if (local_1a == 0) {
              uVar5 = 0xc;
            }
            else if (0xc < local_1a) {
              uVar5 = local_1a - 0xc;
            }
          }
          if (2 < local_10) {
            local_10 = 2;
          }
          FUN_00410088(uVar5,local_10);
          break;
        case 0x4d:
          FUN_004100d4();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_00410104();
          if (local_10 - 1U < 2) {
            FUN_00410088(local_14,local_10,puVar6,param_4);
          }
          else if (local_10 - 1U == 2) {
            FUN_00410068((&DAT_0078a8cc)[local_14]);
          }
          else {
            FUN_00410068(*(undefined4 *)(&DAT_0078a8fc + (uint)local_14 * 4));
          }
          break;
        case 0x4e:
          FUN_004100d4();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0041013c();
          if (2 < local_10) {
            local_10 = 2;
          }
          FUN_00410088(local_1c,local_10,puVar6,param_4);
          break;
        case 0x53:
          FUN_004100d4();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0041013c();
          if (2 < local_10) {
            local_10 = 2;
          }
          FUN_00410088(local_1e,local_10,puVar6,param_4);
          break;
        case 0x54:
          FUN_004100d4();
          if (local_10 == 1) {
            FUN_004103f0(DAT_0078a8c8);
          }
          else {
            FUN_004103f0(DAT_0078a8cc);
          }
          break;
        case 0x59:
          FUN_004100d4();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_00410104();
          if (local_10 < 3) {
            FUN_00410088((uint)local_12 % 100,2,100,param_4);
          }
          else {
            FUN_00410088(local_12,4,puVar6,param_4);
          }
          break;
        case 0x5a:
          FUN_004100d4();
          puVar6 = (undefined1 *)((int)register0x00000010 + -4);
          FUN_0041013c();
          if (3 < local_10) {
            local_10 = 3;
          }
          FUN_00410088(local_20,local_10,puVar6,param_4);
        }
      }
      else {
        uVar1 = FUN_00413100(local_8);
        FUN_00410024(local_8,uVar1);
        local_8 = (byte *)FUN_00413120(local_8);
        local_22 = 0x20;
      }
    }
    *(int *)(param_4 + -0x108) = *(int *)(param_4 + -0x108) + -1;
    puVar6 = puStack_40;
  }
  puStack_40 = puVar6;
  puVar6 = puStack_40;
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_00410b9d;
  puStack_44 = (undefined1 *)0x410b95;
  FUN_00405300(&local_30,2,puVar6);
  return;
}

