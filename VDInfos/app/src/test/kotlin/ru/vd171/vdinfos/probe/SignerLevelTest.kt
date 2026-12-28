/*
 * ======================================================================
 *  VD INFOS  ::  method debugger
 *  Read every device info by every method, then compare.
 *
 *  Copyright (C) 2026  VD171
 *  SPDX-License-Identifier: AGPL-3.0-or-later
 *
 *  Free software under the GNU AGPL v3 or later. NETWORK COPYLEFT: run a
 *  modified version, even as a service, and you MUST offer its source.
 *
 *  Site           : https://vd171.ru
 *  Site           : https://vd.priv8.ru
 *  Source         : https://github.com/VD171/VD-Infos
 *  GitHub         : @VD171 https://github.com/VD171
 *  XDA-Developers : @VD171 https://xdaforums.com/m/vd171.4699873/
 *  XDA thread     : https://xdaforums.com/t/VD-Infos.4097379/
 *  Telegram       : @VD_Priv8 https://t.me/VD_Priv8
 *  Channel        : @Priv8_VD https://t.me/Priv8_VD
 *  Discord        : @VD.Priv8 https://discord.com/users/1296831918989639721
 *  E-mail         : vd.priv8@pm.me
 * ======================================================================
 */
package ru.vd171.vdinfos.probe

import org.bouncycastle.asn1.x500.X500Name
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNull
import org.junit.Test

class SignerLevelTest {

    private fun level(dn: String) = Attestation.subjectLevel(X500Name(dn).encoded)

    @Test
    fun readsTheLevelOfBothProvisioningForms() {
        assertEquals("tee", level("CN=9bf2568eaa426b1c,O=TEE"))
        assertEquals("strongbox", level("O=StrongBox,CN=9bf2568eaa426b1c"))
        assertEquals("tee", level("T=TEE,SERIALNUMBER=c6047571d8f0d17c"))
        assertEquals("strongbox", level("SERIALNUMBER=c6047571d8f0d17c,T=StrongBox"))
    }

    @Test
    fun ignoresNamesWithoutALevel() {
        assertNull(level("CN=Android Keystore Key"))
        assertNull(level("CN=Droid CA2,O=Google LLC"))
        assertNull(level("CN=TEE"))
    }
}
