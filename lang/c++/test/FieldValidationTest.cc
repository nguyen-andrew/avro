/**
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *     https://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "avro/Schema.hh"

#include <boost/test/included/unit_test.hpp>
#include <boost/test/unit_test.hpp>

namespace avro {
namespace fieldvalidation {

void testValidFieldNames() {
    // Test valid field names
    RecordSchema record("TestRecord");
    record.addField("validName", StringSchema());
    record.addField("_underscore", StringSchema());
    record.addField("name123", StringSchema());
    record.addField("camelCase", StringSchema());
}

void testInvalidFieldNames() {
    // Test invalid field names - starting with digit
    {
        RecordSchema record("TestRecord1");
        BOOST_CHECK_THROW(record.addField("1invalid", StringSchema()), Exception);
    }
    
    // Test invalid field names - contains space
    {
        RecordSchema record("TestRecord2");
        BOOST_CHECK_THROW(record.addField("invalid name", StringSchema()), Exception);
    }
    
    // Test invalid field names - contains hyphen
    {
        RecordSchema record("TestRecord3");
        BOOST_CHECK_THROW(record.addField("invalid-name", StringSchema()), Exception);
    }
    
    // Test invalid field names - contains period
    {
        RecordSchema record("TestRecord4");
        BOOST_CHECK_THROW(record.addField("invalid.name", StringSchema()), Exception);
    }
    
    // Test empty field name
    {
        RecordSchema record("TestRecord5");
        BOOST_CHECK_THROW(record.addField("", StringSchema()), Exception);
    }
}

void testValidEnumSymbols() {
    // Test valid enum symbols
    EnumSchema enumSchema("TestEnum");
    enumSchema.addSymbol("valid");
    enumSchema.addSymbol("_underscore");
    enumSchema.addSymbol("UPPER_CASE");
    enumSchema.addSymbol("symbol123");
}

void testInvalidEnumSymbols() {
    // Test invalid enum symbols - starting with digit
    {
        EnumSchema enumSchema("TestEnum1");
        BOOST_CHECK_THROW(enumSchema.addSymbol("1invalid"), Exception);
    }
    
    // Test invalid enum symbols - contains space
    {
        EnumSchema enumSchema("TestEnum2");
        BOOST_CHECK_THROW(enumSchema.addSymbol("invalid symbol"), Exception);
    }
    
    // Test invalid enum symbols - contains hyphen
    {
        EnumSchema enumSchema("TestEnum3");
        BOOST_CHECK_THROW(enumSchema.addSymbol("invalid-symbol"), Exception);
    }
    
    // Test invalid enum symbols - contains period
    {
        EnumSchema enumSchema("TestEnum4");
        BOOST_CHECK_THROW(enumSchema.addSymbol("invalid.symbol"), Exception);
    }
    
    // Test empty enum symbol
    {
        EnumSchema enumSchema("TestEnum5");
        BOOST_CHECK_THROW(enumSchema.addSymbol(""), Exception);
    }
}

} // namespace fieldvalidation
} // namespace avro

boost::unit_test::test_suite *
init_unit_test_suite(int /*argc*/, char * /*argv*/[]) {
    using namespace boost::unit_test;

    auto *ts = BOOST_TEST_SUITE("Avro C++ field validation tests");
    ts->add(BOOST_TEST_CASE(&avro::fieldvalidation::testValidFieldNames));
    ts->add(BOOST_TEST_CASE(&avro::fieldvalidation::testInvalidFieldNames));
    ts->add(BOOST_TEST_CASE(&avro::fieldvalidation::testValidEnumSymbols));
    ts->add(BOOST_TEST_CASE(&avro::fieldvalidation::testInvalidEnumSymbols));
    return ts;
}