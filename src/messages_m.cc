//
// Generated file, do not edit! Created by opp_msgtool 6.2 from messages.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "messages_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

Register_Class(DataPacket)

DataPacket::DataPacket(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

DataPacket::DataPacket(const DataPacket& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

DataPacket::~DataPacket()
{
}

DataPacket& DataPacket::operator=(const DataPacket& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void DataPacket::copy(const DataPacket& other)
{
    this->srcPc = other.srcPc;
    this->dstPc = other.dstPc;
    this->srcRouter = other.srcRouter;
    this->dstRouter = other.dstRouter;
    this->payload = other.payload;
}

void DataPacket::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->srcPc);
    doParsimPacking(b,this->dstPc);
    doParsimPacking(b,this->srcRouter);
    doParsimPacking(b,this->dstRouter);
    doParsimPacking(b,this->payload);
}

void DataPacket::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->srcPc);
    doParsimUnpacking(b,this->dstPc);
    doParsimUnpacking(b,this->srcRouter);
    doParsimUnpacking(b,this->dstRouter);
    doParsimUnpacking(b,this->payload);
}

int DataPacket::getSrcPc() const
{
    return this->srcPc;
}

void DataPacket::setSrcPc(int srcPc)
{
    this->srcPc = srcPc;
}

int DataPacket::getDstPc() const
{
    return this->dstPc;
}

void DataPacket::setDstPc(int dstPc)
{
    this->dstPc = dstPc;
}

int DataPacket::getSrcRouter() const
{
    return this->srcRouter;
}

void DataPacket::setSrcRouter(int srcRouter)
{
    this->srcRouter = srcRouter;
}

int DataPacket::getDstRouter() const
{
    return this->dstRouter;
}

void DataPacket::setDstRouter(int dstRouter)
{
    this->dstRouter = dstRouter;
}

const char * DataPacket::getPayload() const
{
    return this->payload.c_str();
}

void DataPacket::setPayload(const char * payload)
{
    this->payload = payload;
}

class DataPacketDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_srcPc,
        FIELD_dstPc,
        FIELD_srcRouter,
        FIELD_dstRouter,
        FIELD_payload,
    };
  public:
    DataPacketDescriptor();
    virtual ~DataPacketDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(DataPacketDescriptor)

DataPacketDescriptor::DataPacketDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(DataPacket)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

DataPacketDescriptor::~DataPacketDescriptor()
{
    delete[] propertyNames;
}

bool DataPacketDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<DataPacket *>(obj)!=nullptr;
}

const char **DataPacketDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *DataPacketDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int DataPacketDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 5+base->getFieldCount() : 5;
}

unsigned int DataPacketDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_srcPc
        FD_ISEDITABLE,    // FIELD_dstPc
        FD_ISEDITABLE,    // FIELD_srcRouter
        FD_ISEDITABLE,    // FIELD_dstRouter
        FD_ISEDITABLE,    // FIELD_payload
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *DataPacketDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "srcPc",
        "dstPc",
        "srcRouter",
        "dstRouter",
        "payload",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int DataPacketDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "srcPc") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "dstPc") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "srcRouter") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "dstRouter") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "payload") == 0) return baseIndex + 4;
    return base ? base->findField(fieldName) : -1;
}

const char *DataPacketDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_srcPc
        "int",    // FIELD_dstPc
        "int",    // FIELD_srcRouter
        "int",    // FIELD_dstRouter
        "string",    // FIELD_payload
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **DataPacketDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *DataPacketDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int DataPacketDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void DataPacketDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'DataPacket'", field);
    }
}

const char *DataPacketDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string DataPacketDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        case FIELD_srcPc: return long2string(pp->getSrcPc());
        case FIELD_dstPc: return long2string(pp->getDstPc());
        case FIELD_srcRouter: return long2string(pp->getSrcRouter());
        case FIELD_dstRouter: return long2string(pp->getDstRouter());
        case FIELD_payload: return oppstring2string(pp->getPayload());
        default: return "";
    }
}

void DataPacketDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        case FIELD_srcPc: pp->setSrcPc(string2long(value)); break;
        case FIELD_dstPc: pp->setDstPc(string2long(value)); break;
        case FIELD_srcRouter: pp->setSrcRouter(string2long(value)); break;
        case FIELD_dstRouter: pp->setDstRouter(string2long(value)); break;
        case FIELD_payload: pp->setPayload((value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DataPacket'", field);
    }
}

omnetpp::cValue DataPacketDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        case FIELD_srcPc: return pp->getSrcPc();
        case FIELD_dstPc: return pp->getDstPc();
        case FIELD_srcRouter: return pp->getSrcRouter();
        case FIELD_dstRouter: return pp->getDstRouter();
        case FIELD_payload: return pp->getPayload();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'DataPacket' as cValue -- field index out of range?", field);
    }
}

void DataPacketDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        case FIELD_srcPc: pp->setSrcPc(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_dstPc: pp->setDstPc(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_srcRouter: pp->setSrcRouter(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_dstRouter: pp->setDstRouter(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_payload: pp->setPayload(value.stringValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DataPacket'", field);
    }
}

const char *DataPacketDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr DataPacketDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void DataPacketDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    DataPacket *pp = omnetpp::fromAnyPtr<DataPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DataPacket'", field);
    }
}

Register_Class(RouteEntry)

RouteEntry::RouteEntry(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

RouteEntry::RouteEntry(const RouteEntry& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

RouteEntry::~RouteEntry()
{
}

RouteEntry& RouteEntry::operator=(const RouteEntry& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void RouteEntry::copy(const RouteEntry& other)
{
    this->destRouter = other.destRouter;
    this->nextHopGate = other.nextHopGate;
    this->cost = other.cost;
}

void RouteEntry::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->destRouter);
    doParsimPacking(b,this->nextHopGate);
    doParsimPacking(b,this->cost);
}

void RouteEntry::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->destRouter);
    doParsimUnpacking(b,this->nextHopGate);
    doParsimUnpacking(b,this->cost);
}

int RouteEntry::getDestRouter() const
{
    return this->destRouter;
}

void RouteEntry::setDestRouter(int destRouter)
{
    this->destRouter = destRouter;
}

int RouteEntry::getNextHopGate() const
{
    return this->nextHopGate;
}

void RouteEntry::setNextHopGate(int nextHopGate)
{
    this->nextHopGate = nextHopGate;
}

int RouteEntry::getCost() const
{
    return this->cost;
}

void RouteEntry::setCost(int cost)
{
    this->cost = cost;
}

class RouteEntryDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_destRouter,
        FIELD_nextHopGate,
        FIELD_cost,
    };
  public:
    RouteEntryDescriptor();
    virtual ~RouteEntryDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(RouteEntryDescriptor)

RouteEntryDescriptor::RouteEntryDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(RouteEntry)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

RouteEntryDescriptor::~RouteEntryDescriptor()
{
    delete[] propertyNames;
}

bool RouteEntryDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<RouteEntry *>(obj)!=nullptr;
}

const char **RouteEntryDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *RouteEntryDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int RouteEntryDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 3+base->getFieldCount() : 3;
}

unsigned int RouteEntryDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_destRouter
        FD_ISEDITABLE,    // FIELD_nextHopGate
        FD_ISEDITABLE,    // FIELD_cost
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *RouteEntryDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "destRouter",
        "nextHopGate",
        "cost",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int RouteEntryDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "destRouter") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "nextHopGate") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "cost") == 0) return baseIndex + 2;
    return base ? base->findField(fieldName) : -1;
}

const char *RouteEntryDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_destRouter
        "int",    // FIELD_nextHopGate
        "int",    // FIELD_cost
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **RouteEntryDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *RouteEntryDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int RouteEntryDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void RouteEntryDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'RouteEntry'", field);
    }
}

const char *RouteEntryDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string RouteEntryDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        case FIELD_destRouter: return long2string(pp->getDestRouter());
        case FIELD_nextHopGate: return long2string(pp->getNextHopGate());
        case FIELD_cost: return long2string(pp->getCost());
        default: return "";
    }
}

void RouteEntryDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        case FIELD_destRouter: pp->setDestRouter(string2long(value)); break;
        case FIELD_nextHopGate: pp->setNextHopGate(string2long(value)); break;
        case FIELD_cost: pp->setCost(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'RouteEntry'", field);
    }
}

omnetpp::cValue RouteEntryDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        case FIELD_destRouter: return pp->getDestRouter();
        case FIELD_nextHopGate: return pp->getNextHopGate();
        case FIELD_cost: return pp->getCost();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'RouteEntry' as cValue -- field index out of range?", field);
    }
}

void RouteEntryDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        case FIELD_destRouter: pp->setDestRouter(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_nextHopGate: pp->setNextHopGate(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_cost: pp->setCost(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'RouteEntry'", field);
    }
}

const char *RouteEntryDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr RouteEntryDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void RouteEntryDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    RouteEntry *pp = omnetpp::fromAnyPtr<RouteEntry>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'RouteEntry'", field);
    }
}

Register_Class(RoutingTableMsg)

RoutingTableMsg::RoutingTableMsg(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

RoutingTableMsg::RoutingTableMsg(const RoutingTableMsg& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

RoutingTableMsg::~RoutingTableMsg()
{
    for (size_t i = 0; i < routes_arraysize; i++)
        drop(&this->routes[i]);
    delete [] this->routes;
}

RoutingTableMsg& RoutingTableMsg::operator=(const RoutingTableMsg& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void RoutingTableMsg::copy(const RoutingTableMsg& other)
{
    this->routerId = other.routerId;
    for (size_t i = 0; i < routes_arraysize; i++)
        drop(&this->routes[i]);
    delete [] this->routes;
    this->routes = (other.routes_arraysize==0) ? nullptr : new RouteEntry[other.routes_arraysize];
    routes_arraysize = other.routes_arraysize;
    for (size_t i = 0; i < routes_arraysize; i++) {
        this->routes[i] = other.routes[i];
        this->routes[i].setName(other.routes[i].getName());
        take(&this->routes[i]);
    }
}

void RoutingTableMsg::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->routerId);
    b->pack(routes_arraysize);
    doParsimArrayPacking(b,this->routes,routes_arraysize);
}

void RoutingTableMsg::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->routerId);
    delete [] this->routes;
    b->unpack(routes_arraysize);
    if (routes_arraysize == 0) {
        this->routes = nullptr;
    } else {
        this->routes = new RouteEntry[routes_arraysize];
        doParsimArrayUnpacking(b,this->routes,routes_arraysize);
    }
}

int RoutingTableMsg::getRouterId() const
{
    return this->routerId;
}

void RoutingTableMsg::setRouterId(int routerId)
{
    this->routerId = routerId;
}

size_t RoutingTableMsg::getRoutesArraySize() const
{
    return routes_arraysize;
}

const RouteEntry& RoutingTableMsg::getRoutes(size_t k) const
{
    if (k >= routes_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routes_arraysize, (unsigned long)k);
    return this->routes[k];
}

void RoutingTableMsg::setRoutesArraySize(size_t newSize)
{
    RouteEntry *routes2 = (newSize==0) ? nullptr : new RouteEntry[newSize];
    size_t minSize = routes_arraysize < newSize ? routes_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        routes2[i] = this->routes[i];
    for (size_t i = 0; i < routes_arraysize; i++)
        drop(&this->routes[i]);
    delete [] this->routes;
    this->routes = routes2;
    routes_arraysize = newSize;
    for (size_t i = 0; i < routes_arraysize; i++)
        take(&this->routes[i]);
}

void RoutingTableMsg::setRoutes(size_t k, const RouteEntry& routes)
{
    if (k >= routes_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routes_arraysize, (unsigned long)k);
    this->routes[k] = routes;
}

void RoutingTableMsg::insertRoutes(size_t k, const RouteEntry& routes)
{
    if (k > routes_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routes_arraysize, (unsigned long)k);
    size_t newSize = routes_arraysize + 1;
    RouteEntry *routes2 = new RouteEntry[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        routes2[i] = this->routes[i];
    routes2[k] = routes;
    for (i = k + 1; i < newSize; i++)
        routes2[i] = this->routes[i-1];
    for (size_t i = 0; i < routes_arraysize; i++)
        drop(&this->routes[i]);
    delete [] this->routes;
    this->routes = routes2;
    routes_arraysize = newSize;
    for (size_t i = 0; i < routes_arraysize; i++)
        take(&this->routes[i]);
}

void RoutingTableMsg::appendRoutes(const RouteEntry& routes)
{
    insertRoutes(routes_arraysize, routes);
}

void RoutingTableMsg::eraseRoutes(size_t k)
{
    if (k >= routes_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routes_arraysize, (unsigned long)k);
    size_t newSize = routes_arraysize - 1;
    RouteEntry *routes2 = (newSize == 0) ? nullptr : new RouteEntry[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        routes2[i] = this->routes[i];
    for (i = k; i < newSize; i++)
        routes2[i] = this->routes[i+1];
    for (size_t i = 0; i < routes_arraysize; i++)
        drop(&this->routes[i]);
    delete [] this->routes;
    this->routes = routes2;
    routes_arraysize = newSize;
    for (size_t i = 0; i < routes_arraysize; i++)
        take(&this->routes[i]);
}

class RoutingTableMsgDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_routerId,
        FIELD_routes,
    };
  public:
    RoutingTableMsgDescriptor();
    virtual ~RoutingTableMsgDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(RoutingTableMsgDescriptor)

RoutingTableMsgDescriptor::RoutingTableMsgDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(RoutingTableMsg)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

RoutingTableMsgDescriptor::~RoutingTableMsgDescriptor()
{
    delete[] propertyNames;
}

bool RoutingTableMsgDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<RoutingTableMsg *>(obj)!=nullptr;
}

const char **RoutingTableMsgDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *RoutingTableMsgDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int RoutingTableMsgDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 2+base->getFieldCount() : 2;
}

unsigned int RoutingTableMsgDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_routerId
        FD_ISARRAY | FD_ISCOMPOUND | FD_ISCOBJECT | FD_ISCOWNEDOBJECT | FD_ISRESIZABLE,    // FIELD_routes
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *RoutingTableMsgDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "routerId",
        "routes",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int RoutingTableMsgDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "routerId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "routes") == 0) return baseIndex + 1;
    return base ? base->findField(fieldName) : -1;
}

const char *RoutingTableMsgDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_routerId
        "RouteEntry",    // FIELD_routes
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **RoutingTableMsgDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *RoutingTableMsgDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int RoutingTableMsgDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        case FIELD_routes: return pp->getRoutesArraySize();
        default: return 0;
    }
}

void RoutingTableMsgDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        case FIELD_routes: pp->setRoutesArraySize(size); break;
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'RoutingTableMsg'", field);
    }
}

const char *RoutingTableMsgDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string RoutingTableMsgDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        case FIELD_routerId: return long2string(pp->getRouterId());
        case FIELD_routes: return pp->getRoutes(i).str();
        default: return "";
    }
}

void RoutingTableMsgDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        case FIELD_routerId: pp->setRouterId(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'RoutingTableMsg'", field);
    }
}

omnetpp::cValue RoutingTableMsgDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        case FIELD_routerId: return pp->getRouterId();
        case FIELD_routes: return omnetpp::toAnyPtr(&pp->getRoutes(i)); break;
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'RoutingTableMsg' as cValue -- field index out of range?", field);
    }
}

void RoutingTableMsgDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        case FIELD_routerId: pp->setRouterId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'RoutingTableMsg'", field);
    }
}

const char *RoutingTableMsgDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_routes: return omnetpp::opp_typename(typeid(RouteEntry));
        default: return nullptr;
    };
}

omnetpp::any_ptr RoutingTableMsgDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        case FIELD_routes: return omnetpp::toAnyPtr(&pp->getRoutes(i)); break;
        default: return omnetpp::any_ptr(nullptr);
    }
}

void RoutingTableMsgDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    RoutingTableMsg *pp = omnetpp::fromAnyPtr<RoutingTableMsg>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'RoutingTableMsg'", field);
    }
}

Register_Class(LinkUsageMsg)

LinkUsageMsg::LinkUsageMsg(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

LinkUsageMsg::LinkUsageMsg(const LinkUsageMsg& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

LinkUsageMsg::~LinkUsageMsg()
{
}

LinkUsageMsg& LinkUsageMsg::operator=(const LinkUsageMsg& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void LinkUsageMsg::copy(const LinkUsageMsg& other)
{
    this->fromRouter = other.fromRouter;
    this->toRouter = other.toRouter;
}

void LinkUsageMsg::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->fromRouter);
    doParsimPacking(b,this->toRouter);
}

void LinkUsageMsg::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->fromRouter);
    doParsimUnpacking(b,this->toRouter);
}

int LinkUsageMsg::getFromRouter() const
{
    return this->fromRouter;
}

void LinkUsageMsg::setFromRouter(int fromRouter)
{
    this->fromRouter = fromRouter;
}

int LinkUsageMsg::getToRouter() const
{
    return this->toRouter;
}

void LinkUsageMsg::setToRouter(int toRouter)
{
    this->toRouter = toRouter;
}

class LinkUsageMsgDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_fromRouter,
        FIELD_toRouter,
    };
  public:
    LinkUsageMsgDescriptor();
    virtual ~LinkUsageMsgDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(LinkUsageMsgDescriptor)

LinkUsageMsgDescriptor::LinkUsageMsgDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(LinkUsageMsg)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

LinkUsageMsgDescriptor::~LinkUsageMsgDescriptor()
{
    delete[] propertyNames;
}

bool LinkUsageMsgDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<LinkUsageMsg *>(obj)!=nullptr;
}

const char **LinkUsageMsgDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *LinkUsageMsgDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int LinkUsageMsgDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 2+base->getFieldCount() : 2;
}

unsigned int LinkUsageMsgDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_fromRouter
        FD_ISEDITABLE,    // FIELD_toRouter
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *LinkUsageMsgDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "fromRouter",
        "toRouter",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int LinkUsageMsgDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "fromRouter") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "toRouter") == 0) return baseIndex + 1;
    return base ? base->findField(fieldName) : -1;
}

const char *LinkUsageMsgDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_fromRouter
        "int",    // FIELD_toRouter
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **LinkUsageMsgDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *LinkUsageMsgDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int LinkUsageMsgDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void LinkUsageMsgDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'LinkUsageMsg'", field);
    }
}

const char *LinkUsageMsgDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string LinkUsageMsgDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        case FIELD_fromRouter: return long2string(pp->getFromRouter());
        case FIELD_toRouter: return long2string(pp->getToRouter());
        default: return "";
    }
}

void LinkUsageMsgDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        case FIELD_fromRouter: pp->setFromRouter(string2long(value)); break;
        case FIELD_toRouter: pp->setToRouter(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkUsageMsg'", field);
    }
}

omnetpp::cValue LinkUsageMsgDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        case FIELD_fromRouter: return pp->getFromRouter();
        case FIELD_toRouter: return pp->getToRouter();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'LinkUsageMsg' as cValue -- field index out of range?", field);
    }
}

void LinkUsageMsgDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        case FIELD_fromRouter: pp->setFromRouter(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_toRouter: pp->setToRouter(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkUsageMsg'", field);
    }
}

const char *LinkUsageMsgDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr LinkUsageMsgDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void LinkUsageMsgDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    LinkUsageMsg *pp = omnetpp::fromAnyPtr<LinkUsageMsg>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'LinkUsageMsg'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

